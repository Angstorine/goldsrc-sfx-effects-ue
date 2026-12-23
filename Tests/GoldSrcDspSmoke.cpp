#include <cmath>
#include <cstdint>
#include <iostream>
#include <vector>

#include "../Plugins/GoldSrcAudio/Source/GoldSrcAudio/Private/DSP/GoldSrcProcessor.h"

namespace {

constexpr int32_t kBlockSize = 256;
constexpr int32_t kBlockCount = 8;

bool CheckBlock(const std::vector<float>& left, const std::vector<float>& right)
{
    for (size_t i = 0; i < left.size(); ++i)
    {
        if (!std::isfinite(left[i]) || !std::isfinite(right[i]) ||
            std::fabs(left[i]) > 32.0f || std::fabs(right[i]) > 32.0f)
        {
            std::cerr << "Invalid sample at index " << i << ": " << left[i] << ", " << right[i] << '\n';
            return false;
        }
    }
    return true;
}

} // namespace

int main()
{
    std::vector<float> input_l(kBlockSize);
    std::vector<float> input_r(kBlockSize);
    std::vector<float> output_l(kBlockSize);
    std::vector<float> output_r(kBlockSize);
    int32_t configurations = 0;

    for (int32_t alpha = 0; alpha < 2; ++alpha)
    {
        for (int32_t rate = 0; rate < hldsp::kSampleRateCount; ++rate)
        {
            for (int32_t depth = 0; depth < hldsp::kBitDepthCount; ++depth)
            {
                for (int32_t preset = 0; preset < 29; ++preset)
                {
                    goldsrc::FProcessorSettings settings;
                    settings.preset_row = preset;
                    settings.source_rate = rate;
                    settings.bit_depth = depth;
                    settings.alpha = alpha != 0;
                    settings.game_mono = (preset & 1) != 0;
                    settings.dither = (preset & 2) != 0;

                    goldsrc::FProcessor processor;
                    processor.Initialize(48000.0f, settings);
                    for (int32_t block = 0; block < kBlockCount; ++block)
                    {
                        for (int32_t i = 0; i < kBlockSize; ++i)
                        {
                            const double time = static_cast<double>(block * kBlockSize + i) / 48000.0;
                            input_l[i] = static_cast<float>(0.4 * std::sin(6.28318530718 * 440.0 * time));
                            input_r[i] = static_cast<float>(0.3 * std::sin(6.28318530718 * 523.0 * time));
                        }
                        processor.ProcessBlock(input_l.data(), input_r.data(), output_l.data(), output_r.data(),
                                               kBlockSize);
                        if (!CheckBlock(output_l, output_r))
                        {
                            std::cerr << "Failure: preset=" << preset << " alpha=" << alpha
                                      << " rate=" << rate << " depth=" << depth << '\n';
                            return 1;
                        }
                    }
                    ++configurations;
                }
            }
        }
    }

    // Room zero in native mode must be an exact pass-through.
    goldsrc::FProcessorSettings off;
    off.preset_row = 0;
    goldsrc::FProcessor passthrough;
    passthrough.Initialize(48000.0f, off);
    for (int32_t i = 0; i < kBlockSize; ++i)
    {
        input_l[i] = static_cast<float>(i) / kBlockSize - 0.5f;
        input_r[i] = 0.25f - static_cast<float>(i) / (2 * kBlockSize);
    }
    passthrough.ProcessBlock(input_l.data(), input_r.data(), output_l.data(), output_r.data(), kBlockSize);
    if (input_l != output_l || input_r != output_r)
    {
        std::cerr << "Native Off preset is not bit-transparent\n";
        return 2;
    }

    // Exercise runtime changes and mono input as well.
    goldsrc::FProcessor dynamic_processor;
    dynamic_processor.Initialize(44100.0f, off);
    for (int32_t preset = 28; preset >= 0; --preset)
    {
        off.preset_row = preset;
        off.source_rate = preset % hldsp::kSampleRateCount;
        off.alpha = (preset % 3) == 0;
        dynamic_processor.SetSettings(off);
        dynamic_processor.ProcessBlock(input_l.data(), nullptr, output_l.data(), output_r.data(), kBlockSize);
        if (!CheckBlock(output_l, output_r))
            return 3;
    }

    std::cout << "GoldSrc DSP smoke test passed: " << configurations
              << " configurations, runtime changes and native pass-through\n";
    return 0;
}
