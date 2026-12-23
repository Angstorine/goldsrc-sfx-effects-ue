#pragma once

#include "CoreMinimal.h"
#include "Sound/SoundEffectSubmix.h"
#include "Templates/UniquePtr.h"
#include "GoldSrcAudioTypes.h"
#include <vector>
#include "GoldSrcSubmixEffect.generated.h"

namespace goldsrc {
class FProcessor;
}

class GOLDSRCAUDIO_API FGoldSrcSubmixEffect final : public FSoundEffectSubmix
{
public:
    FGoldSrcSubmixEffect();
    virtual ~FGoldSrcSubmixEffect() override;

    virtual void Init(const FSoundEffectSubmixInitData& InData) override;
    virtual void OnPresetChanged() override;
    virtual void OnProcessAudio(const FSoundEffectSubmixInputData& InData,
                                FSoundEffectSubmixOutputData& OutData) override;

private:
    void ApplySettings(const FGoldSrcSubmixEffectSettings& NewSettings);

    float SampleRate = 44100.0f;
    float LastMix = 0.0f;
    FGoldSrcSubmixEffectSettings EffectSettings;
    TUniquePtr<goldsrc::FProcessor> Processor;

    std::vector<float> InputL;
    std::vector<float> InputR;
    std::vector<float> WetL;
    std::vector<float> WetR;
};

UCLASS(BlueprintType, ClassGroup = AudioSubmixEffect)
class GOLDSRCAUDIO_API UGoldSrcSubmixEffectPreset : public USoundEffectSubmixPreset
{
    GENERATED_BODY()

public:
    EFFECT_PRESET_METHODS(GoldSrcSubmixEffect)

    UFUNCTION(BlueprintCallable, Category = "GoldSrc")
    void SetSettings(const FGoldSrcSubmixEffectSettings& NewSettings);

    UFUNCTION(BlueprintCallable, Category = "GoldSrc")
    void SetAmount(float NewAmount);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GoldSrc", meta = (ShowOnlyInnerProperties))
    FGoldSrcSubmixEffectSettings Settings;
};
