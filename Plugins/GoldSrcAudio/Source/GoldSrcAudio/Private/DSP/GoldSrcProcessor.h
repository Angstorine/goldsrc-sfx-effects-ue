#pragma once

#include <cstdint>
#include <optional>
#include <vector>

#include "params.h"
#include "resampler.h"
#include "room_dsp.h"

namespace goldsrc {

struct FProcessorSettings
{
    int32_t preset_row = 1;
    int32_t source_rate = 0;
    int32_t bit_depth = 0;
    bool game_mono = false;
    bool alpha = false;
    bool dither = false;
    bool override_room = false;
    hldsp::RoomPreset custom_room{};
};

// Unreal-independent stereo processor. The public Unreal effect only deinterleaves
// audio and translates its reflected settings into this structure.
class FProcessor
{
public:
    void Initialize(float host_rate, const FProcessorSettings& settings);
    void SetSettings(const FProcessorSettings& settings);
    void Reset(float host_rate);

    // Input and output arrays contain num_samples values each. in_r may be null for mono input.
    void ProcessBlock(const float* in_l, const float* in_r, float* out_l, float* out_r,
                      int32_t num_samples);

private:
    double ChainClock(double host_rate) const;
    void Rebuild(float host_rate);
    void Rechain(double chain_rate);
    void ApplyBandRate(double host_rate);
    void ApplyRoomSettings();
    void SetCustomParameter(int32_t index, float value);

    static FProcessorSettings Sanitize(const FProcessorSettings& settings);
    static bool SameCustomRoom(const hldsp::RoomPreset& a, const hldsp::RoomPreset& b);

    bool initialized_ = false;
    float host_rate_ = 44100.0f;
    FProcessorSettings settings_{};

    hldsp::HlRoomParams params_;
    std::optional<hldsp::RoomDspState> state_;
    hldsp::RoomPreset last_plain_{};

    int32_t band_item_ = -1;
    double clock_ = hldsp::kSoundDmaSpeed;
    uint32_t dither_seed_ = 1u;

    hldsp::GameBandLimit band_;
    std::vector<float> frame_l_;
    std::vector<float> frame_r_;
    std::vector<float> grid_l_;
    std::vector<float> grid_r_;
};

} // namespace goldsrc
