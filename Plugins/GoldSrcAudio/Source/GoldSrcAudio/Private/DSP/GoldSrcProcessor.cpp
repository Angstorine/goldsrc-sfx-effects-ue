#include "GoldSrcProcessor.h"

#include <algorithm>
#include <cmath>

#include "factory_tables.h"

namespace goldsrc {
namespace {

float ClampFinite(float value, float minimum, float maximum)
{
    if (!std::isfinite(value))
        return minimum;
    return value < minimum ? minimum : (value > maximum ? maximum : value);
}

} // namespace

FProcessorSettings FProcessor::Sanitize(const FProcessorSettings& settings)
{
    FProcessorSettings result = settings;
    result.preset_row = std::max(0, std::min(28, result.preset_row));
    result.source_rate = std::max(0, std::min(hldsp::kSampleRateCount - 1, result.source_rate));
    result.bit_depth = std::max(0, std::min(hldsp::kBitDepthCount - 1, result.bit_depth));

    hldsp::RoomPreset& room = result.custom_room;
    room.room_lp = ClampFinite(room.room_lp, 0.0f, 1.0f);
    room.room_mod = ClampFinite(room.room_mod, 0.0f, 1.0f);
    room.room_size = ClampFinite(room.room_size, 0.0f, 0.15f);
    room.room_refl = ClampFinite(room.room_refl, 0.0f, 1.0f);
    room.room_rvblp = ClampFinite(room.room_rvblp, 0.0f, 1.0f);
    room.room_delay = ClampFinite(room.room_delay, 0.0f, 0.4f);
    room.room_feedback = ClampFinite(room.room_feedback, 0.0f, 1.0f);
    room.room_dlylp = ClampFinite(room.room_dlylp, 0.0f, 1.0f);
    room.room_left = ClampFinite(room.room_left, 0.0f, 0.1f);
    return result;
}

bool FProcessor::SameCustomRoom(const hldsp::RoomPreset& a, const hldsp::RoomPreset& b)
{
    return !a.differs_from(b);
}

void FProcessor::Initialize(float host_rate, const FProcessorSettings& settings)
{
    settings_ = Sanitize(settings);
    host_rate_ = host_rate > 1.0f && std::isfinite(host_rate) ? host_rate : 44100.0f;
    initialized_ = true;
    band_item_ = -1;
    ApplyRoomSettings();
    Rebuild(host_rate_);
}

void FProcessor::Reset(float host_rate)
{
    host_rate_ = host_rate > 1.0f && std::isfinite(host_rate) ? host_rate : 44100.0f;
    dither_seed_ = 1u;
    Rebuild(host_rate_);
}

double FProcessor::ChainClock(double host_rate) const
{
    if (settings_.source_rate == 0)
        return host_rate;
    return settings_.alpha ? hldsp::kSound11k : hldsp::kSoundDmaSpeed;
}

void FProcessor::Rebuild(float host_rate)
{
    Rechain(ChainClock(host_rate));
    band_item_ = -1;
    ApplyBandRate(host_rate);
}

void FProcessor::Rechain(double chain_rate)
{
    clock_ = chain_rate;
    params_.set_sample_rate(static_cast<float>(chain_rate));
    params_.reset_smothers();
    state_.emplace(static_cast<float>(chain_rate));
    state_->set_alpha(settings_.alpha);
    last_plain_ = params_.plain_preset();
    state_->apply_preset(last_plain_);
}

void FProcessor::ApplyBandRate(double host_rate)
{
    if (band_item_ == settings_.source_rate)
        return;

    band_item_ = settings_.source_rate;
    band_.configure(host_rate,
                    hldsp::kSampleRateRates[static_cast<size_t>(settings_.source_rate)],
                    settings_.alpha ? hldsp::kAlphaMixer : hldsp::kReleaseMixer);

    const double chain_rate = ChainClock(host_rate);
    if (chain_rate != clock_)
        Rechain(chain_rate);
}

void FProcessor::SetCustomParameter(int32_t index, float value)
{
    // The normalized setter applies the original plug-in's parameter limits.
    params_.set_normalized(index, hldsp::param_normalize(index, value));
}

void FProcessor::ApplyRoomSettings()
{
    if (settings_.override_room)
    {
        const hldsp::RoomPreset& room = settings_.custom_room;
        SetCustomParameter(hldsp::HlRoomParams::kRoomLp, room.room_lp);
        SetCustomParameter(hldsp::HlRoomParams::kRoomMod, room.room_mod);
        SetCustomParameter(hldsp::HlRoomParams::kRoomSize, room.room_size);
        SetCustomParameter(hldsp::HlRoomParams::kRoomRefl, room.room_refl);
        SetCustomParameter(hldsp::HlRoomParams::kRoomRvblp, room.room_rvblp);
        SetCustomParameter(hldsp::HlRoomParams::kRoomDelay, room.room_delay);
        SetCustomParameter(hldsp::HlRoomParams::kRoomFeedback, room.room_feedback);
        SetCustomParameter(hldsp::HlRoomParams::kRoomDlylp, room.room_dlylp);
        SetCustomParameter(hldsp::HlRoomParams::kRoomLeft, room.room_left);
        return;
    }

    const hldsp::RoomPreset& room = settings_.alpha
        ? hldsp::ROOM_PRESETS_ALPHA[static_cast<size_t>(settings_.preset_row)]
        : hldsp::ROOM_PRESETS[static_cast<size_t>(settings_.preset_row)];
    params_.set_plain(hldsp::HlRoomParams::kRoomLp, room.room_lp);
    params_.set_plain(hldsp::HlRoomParams::kRoomMod, room.room_mod);
    params_.set_plain(hldsp::HlRoomParams::kRoomSize, room.room_size);
    params_.set_plain(hldsp::HlRoomParams::kRoomRefl, room.room_refl);
    params_.set_plain(hldsp::HlRoomParams::kRoomRvblp, room.room_rvblp);
    params_.set_plain(hldsp::HlRoomParams::kRoomDelay, room.room_delay);
    params_.set_plain(hldsp::HlRoomParams::kRoomFeedback, room.room_feedback);
    params_.set_plain(hldsp::HlRoomParams::kRoomDlylp, room.room_dlylp);
    params_.set_plain(hldsp::HlRoomParams::kRoomLeft, room.room_left);
}

void FProcessor::SetSettings(const FProcessorSettings& settings)
{
    if (!initialized_)
    {
        Initialize(host_rate_, settings);
        return;
    }

    const FProcessorSettings next = Sanitize(settings);
    const bool engine_changed = next.alpha != settings_.alpha;
    const bool rate_changed = next.source_rate != settings_.source_rate;
    const bool room_changed = next.override_room != settings_.override_room ||
                              next.preset_row != settings_.preset_row ||
                              !SameCustomRoom(next.custom_room, settings_.custom_room);

    settings_ = next;

    if (engine_changed)
        Rebuild(host_rate_);
    else if (rate_changed)
        ApplyBandRate(host_rate_);

    if (engine_changed || room_changed)
        ApplyRoomSettings();
}

void FProcessor::ProcessBlock(const float* in_l, const float* in_r, float* out_l, float* out_r,
                              int32_t num_samples)
{
    if (!initialized_)
        Initialize(host_rate_, settings_);
    if (!in_l || !out_l || !out_r || num_samples <= 0)
        return;

    if (!in_r)
        in_r = in_l;

    const hldsp::RoomPreset plain = params_.plain_preset();
    if (plain.differs_from(last_plain_))
    {
        state_->apply_preset(plain);
        last_plain_ = plain;
    }

    float peak = 0.0f;
    for (int32_t i = 0; i < num_samples; ++i)
        peak = std::max(peak, std::max(std::fabs(in_l[i]), std::fabs(in_r[i])));

    const int32_t bits = hldsp::kBitDepthValues[static_cast<size_t>(settings_.bit_depth)];
    const double level = static_cast<double>(peak);
    auto source_grid = [this, bits, level](float& left, float& right)
    {
        if (settings_.game_mono)
        {
            const float mono = (left + right) * 0.5f;
            left = mono;
            right = mono;
        }
        hldsp::quantize_depth(&left, &right, 1, bits, &dither_seed_, level, settings_.dither);
    };

    if (band_.passthrough())
    {
        for (int32_t i = 0; i < num_samples; ++i)
        {
            float left = in_l[i];
            float right = in_r[i];
            source_grid(left, right);
            const hldsp::RoomPreset room = params_.smoothed_preset();
            state_->process_sample_pair(left, right, room);
            out_l[i] = left;
            out_r[i] = right;
        }
        return;
    }

    const size_t frames_needed = static_cast<size_t>(num_samples) + 2;
    const size_t grid_needed = 2 * static_cast<size_t>(num_samples) + 8;
    if (frame_l_.size() < frames_needed)
    {
        frame_l_.resize(frames_needed);
        frame_r_.resize(frames_needed);
    }
    if (grid_l_.size() < grid_needed)
    {
        grid_l_.resize(grid_needed);
        grid_r_.resize(grid_needed);
    }

    const int32_t frames = band_.push(in_l, in_r, num_samples, frame_l_.data(), frame_r_.data());
    for (int32_t i = 0; i < frames; ++i)
        source_grid(frame_l_[i], frame_r_[i]);

    const int32_t grid = band_.run_hops(frame_l_.data(), frame_r_.data(), frames,
                                       grid_l_.data(), grid_r_.data());
    for (int32_t i = 0; i < grid; ++i)
    {
        const hldsp::RoomPreset room = params_.smoothed_preset();
        state_->process_sample_pair(grid_l_[i], grid_r_[i], room);
    }

    band_.pull(grid_l_.data(), grid_r_.data(), grid, out_l, out_r, num_samples);
}

} // namespace goldsrc
