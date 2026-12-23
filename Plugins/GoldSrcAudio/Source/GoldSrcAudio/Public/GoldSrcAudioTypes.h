#pragma once

#include "CoreMinimal.h"
#include "GoldSrcAudioTypes.generated.h"

UENUM(BlueprintType)
enum class EGoldSrcEngineVersion : uint8
{
    Release UMETA(DisplayName = "Half-Life / GoldSrc Release"),
    Alpha052 UMETA(DisplayName = "Half-Life Alpha 0.52")
};

UENUM(BlueprintType)
enum class EGoldSrcRoomPreset : uint8
{
    Off = 0 UMETA(DisplayName = "00: Off"),
    Generic = 1 UMETA(DisplayName = "01: Generic"),
    MetalSmall = 2 UMETA(DisplayName = "02: Metal - Small"),
    MetalMedium = 3 UMETA(DisplayName = "03: Metal - Medium"),
    MetalLarge = 4 UMETA(DisplayName = "04: Metal - Large"),
    TunnelSmall = 5 UMETA(DisplayName = "05: Tunnel - Small"),
    TunnelMedium = 6 UMETA(DisplayName = "06: Tunnel - Medium"),
    TunnelLarge = 7 UMETA(DisplayName = "07: Tunnel - Large"),
    ChamberSmall = 8 UMETA(DisplayName = "08: Chamber - Small"),
    ChamberMedium = 9 UMETA(DisplayName = "09: Chamber - Medium"),
    ChamberLarge = 10 UMETA(DisplayName = "10: Chamber - Large"),
    BrightSmall = 11 UMETA(DisplayName = "11: Bright - Small"),
    BrightMedium = 12 UMETA(DisplayName = "12: Bright - Medium"),
    BrightLarge = 13 UMETA(DisplayName = "13: Bright - Large"),
    Water1 = 14 UMETA(DisplayName = "14: Water 1"),
    Water2 = 15 UMETA(DisplayName = "15: Water 2"),
    Water3 = 16 UMETA(DisplayName = "16: Water 3"),
    ConcreteSmall = 17 UMETA(DisplayName = "17: Concrete - Small"),
    ConcreteMedium = 18 UMETA(DisplayName = "18: Concrete - Medium"),
    ConcreteLarge = 19 UMETA(DisplayName = "19: Concrete - Large"),
    Big1 = 20 UMETA(DisplayName = "20: Big 1"),
    Big2 = 21 UMETA(DisplayName = "21: Big 2"),
    Big3 = 22 UMETA(DisplayName = "22: Big 3"),
    CavernSmall = 23 UMETA(DisplayName = "23: Cavern - Small"),
    CavernMedium = 24 UMETA(DisplayName = "24: Cavern - Medium"),
    CavernLarge = 25 UMETA(DisplayName = "25: Cavern - Large"),
    Weirdo1 = 26 UMETA(DisplayName = "26: Weirdo 1"),
    Weirdo2 = 27 UMETA(DisplayName = "27: Weirdo 2"),
    Weirdo3 = 28 UMETA(DisplayName = "28: Weirdo 3")
};

UENUM(BlueprintType)
enum class EGoldSrcSourceRate : uint8
{
    Native = 0 UMETA(DisplayName = "Native - no resampling"),
    Rate44100 = 1 UMETA(DisplayName = "44100 Hz - folded to 11025 Hz"),
    Rate22050 = 2 UMETA(DisplayName = "22050 Hz"),
    Rate11025 = 3 UMETA(DisplayName = "11025 Hz")
};

UENUM(BlueprintType)
enum class EGoldSrcBitDepth : uint8
{
    Native = 0 UMETA(DisplayName = "Native"),
    Bit16 = 1 UMETA(DisplayName = "16 bit"),
    Bit8 = 2 UMETA(DisplayName = "8 bit")
};

USTRUCT(BlueprintType)
struct GOLDSRCAUDIO_API FGoldSrcRoomParameters
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GoldSrc|Room")
    bool bLowPass = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GoldSrc|Room")
    bool bAmplitudeModulation = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GoldSrc|Room", meta = (ClampMin = "0.0", ClampMax = "0.15", UIMin = "0.0", UIMax = "0.15"))
    float ReverbSize = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GoldSrc|Room", meta = (ClampMin = "0.0", ClampMax = "1.0", UIMin = "0.0", UIMax = "1.0"))
    float ReverbReflections = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GoldSrc|Room")
    bool bReverbLowPass = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GoldSrc|Room", meta = (ClampMin = "0.0", ClampMax = "0.4", UIMin = "0.0", UIMax = "0.4", Units = "Seconds"))
    float Delay = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GoldSrc|Room", meta = (ClampMin = "0.0", ClampMax = "1.0", UIMin = "0.0", UIMax = "1.0"))
    float DelayFeedback = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GoldSrc|Room")
    bool bDelayLowPass = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GoldSrc|Room", meta = (ClampMin = "0.0", ClampMax = "0.1", UIMin = "0.0", UIMax = "0.1", Units = "Seconds"))
    float StereoDelay = 0.0f;
};

USTRUCT(BlueprintType)
struct GOLDSRCAUDIO_API FGoldSrcSubmixEffectSettings
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GoldSrc|Room")
    EGoldSrcEngineVersion EngineVersion = EGoldSrcEngineVersion::Release;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GoldSrc|Room")
    EGoldSrcRoomPreset RoomPreset = EGoldSrcRoomPreset::Generic;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GoldSrc|Room", meta = (DisplayName = "Override Room Parameters"))
    bool bOverrideRoomParameters = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GoldSrc|Room", meta = (EditCondition = "bOverrideRoomParameters", EditConditionHides))
    FGoldSrcRoomParameters CustomRoom;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GoldSrc|Emulation")
    EGoldSrcSourceRate SourceRate = EGoldSrcSourceRate::Native;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GoldSrc|Emulation", meta = (DisplayName = "Game Mono"))
    bool bGameMono = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GoldSrc|Emulation")
    EGoldSrcBitDepth BitDepth = EGoldSrcBitDepth::Native;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GoldSrc|Emulation")
    bool bDither = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GoldSrc|Mix", meta = (ClampMin = "0.0", ClampMax = "1.0", UIMin = "0.0", UIMax = "1.0"))
    float WetMix = 1.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Category = "GoldSrc|Runtime", meta = (ClampMin = "0.0", ClampMax = "1.0"))
    float Amount = 1.0f;
};
