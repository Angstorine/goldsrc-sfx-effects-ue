#include "GoldSrcSubmixEffect.h"

#include "DSP/GoldSrcProcessor.h"
#include "Sound/SoundEffectSubmix.h"

namespace {

goldsrc::FProcessorSettings MakeProcessorSettings(const FGoldSrcSubmixEffectSettings& Settings)
{
    goldsrc::FProcessorSettings Result;
    Result.preset_row = static_cast<int32>(Settings.RoomPreset);
    Result.source_rate = static_cast<int32>(Settings.SourceRate);
    Result.bit_depth = static_cast<int32>(Settings.BitDepth);
    Result.game_mono = Settings.bGameMono;
    Result.alpha = Settings.EngineVersion == EGoldSrcEngineVersion::Alpha052;
    Result.dither = Settings.bDither;
    Result.override_room = Settings.bOverrideRoomParameters;

    const FGoldSrcRoomParameters& Room = Settings.CustomRoom;
    Result.custom_room.room_lp = Room.bLowPass ? 1.0f : 0.0f;
    Result.custom_room.room_mod = Room.bAmplitudeModulation ? 1.0f : 0.0f;
    Result.custom_room.room_size = Room.ReverbSize;
    Result.custom_room.room_refl = Room.ReverbReflections;
    Result.custom_room.room_rvblp = Room.bReverbLowPass ? 1.0f : 0.0f;
    Result.custom_room.room_delay = Room.Delay;
    Result.custom_room.room_feedback = Room.DelayFeedback;
    Result.custom_room.room_dlylp = Room.bDelayLowPass ? 1.0f : 0.0f;
    Result.custom_room.room_left = Room.StereoDelay;
    return Result;
}

} // namespace

FGoldSrcSubmixEffect::FGoldSrcSubmixEffect()
    : Processor(MakeUnique<goldsrc::FProcessor>())
{
}

FGoldSrcSubmixEffect::~FGoldSrcSubmixEffect() = default;

void FGoldSrcSubmixEffect::Init(const FSoundEffectSubmixInitData& InData)
{
    SampleRate = InData.SampleRate > 1.0f ? InData.SampleRate : 44100.0f;
    LastMix = 0.0f;

    if (InData.PresetSettings)
        EffectSettings = *static_cast<const FGoldSrcSubmixEffectSettings*>(InData.PresetSettings);

    Processor->Initialize(SampleRate, MakeProcessorSettings(EffectSettings));
}

void FGoldSrcSubmixEffect::OnPresetChanged()
{
    GET_EFFECT_SETTINGS(GoldSrcSubmixEffect);
    ApplySettings(Settings);
}

void FGoldSrcSubmixEffect::ApplySettings(const FGoldSrcSubmixEffectSettings& NewSettings)
{
    EffectSettings = NewSettings;
    if (Processor.IsValid())
        Processor->SetSettings(MakeProcessorSettings(EffectSettings));
}

void FGoldSrcSubmixEffect::OnProcessAudio(const FSoundEffectSubmixInputData& InData,
                                          FSoundEffectSubmixOutputData& OutData)
{
    if (!InData.AudioBuffer || !OutData.AudioBuffer)
        return;

    const Audio::FAlignedFloatBuffer& Input = *InData.AudioBuffer;
    Audio::FAlignedFloatBuffer& Output = *OutData.AudioBuffer;
    const int32 NumFrames = FMath::Max(0, InData.NumFrames);
    const int32 InChannels = FMath::Max(0, InData.NumChannels);
    const int32 OutChannels = FMath::Max(0, OutData.NumChannels);
    const int32 OutputSamples = NumFrames * OutChannels;

    Output.SetNumUninitialized(OutputSamples, false);
    if (OutputSamples == 0)
        return;
    if (InChannels == 0)
    {
        FMemory::Memzero(Output.GetData(), OutputSamples * sizeof(float));
        return;
    }

    // Start with a dry copy. This also passes channels above stereo through unchanged.
    for (int32 Frame = 0; Frame < NumFrames; ++Frame)
    {
        for (int32 Channel = 0; Channel < OutChannels; ++Channel)
        {
            const int32 SourceChannel = InChannels == 1 ? 0 : Channel;
            const float Dry = SourceChannel < InChannels
                ? Input[Frame * InChannels + SourceChannel]
                : 0.0f;
            Output[Frame * OutChannels + Channel] = Dry;
        }
    }

    const float TargetMix = FMath::Clamp(EffectSettings.Amount * EffectSettings.WetMix, 0.0f, 1.0f);
    if (!Processor.IsValid() || (TargetMix <= KINDA_SMALL_NUMBER && LastMix <= KINDA_SMALL_NUMBER))
        return;

    const size_t Needed = static_cast<size_t>(NumFrames);
    if (InputL.size() < Needed)
    {
        InputL.resize(Needed);
        InputR.resize(Needed);
        WetL.resize(Needed);
        WetR.resize(Needed);
    }

    for (int32 Frame = 0; Frame < NumFrames; ++Frame)
    {
        InputL[Frame] = Input[Frame * InChannels];
        InputR[Frame] = InChannels == 1 ? InputL[Frame] : Input[Frame * InChannels + 1];
    }

    Processor->ProcessBlock(InputL.data(), InputR.data(), WetL.data(), WetR.data(), NumFrames);

    const float MixStep = NumFrames > 0 ? (TargetMix - LastMix) / NumFrames : 0.0f;
    float Mix = LastMix;
    for (int32 Frame = 0; Frame < NumFrames; ++Frame)
    {
        Mix += MixStep;
        const int32 OutputIndex = Frame * OutChannels;
        if (OutChannels == 1)
        {
            const float Dry = Output[OutputIndex];
            const float Wet = (WetL[Frame] + WetR[Frame]) * 0.5f;
            Output[OutputIndex] = Dry + Mix * (Wet - Dry);
        }
        else
        {
            const float DryL = Output[OutputIndex];
            const float DryR = Output[OutputIndex + 1];
            Output[OutputIndex] = DryL + Mix * (WetL[Frame] - DryL);
            Output[OutputIndex + 1] = DryR + Mix * (WetR[Frame] - DryR);
        }
    }
    LastMix = TargetMix;
}

void UGoldSrcSubmixEffectPreset::SetSettings(const FGoldSrcSubmixEffectSettings& NewSettings)
{
    UpdateSettings(NewSettings);
}

void UGoldSrcSubmixEffectPreset::SetAmount(float NewAmount)
{
    FGoldSrcSubmixEffectSettings NewSettings = Settings;
    NewSettings.Amount = FMath::Clamp(NewAmount, 0.0f, 1.0f);
    UpdateSettings(NewSettings);
}
