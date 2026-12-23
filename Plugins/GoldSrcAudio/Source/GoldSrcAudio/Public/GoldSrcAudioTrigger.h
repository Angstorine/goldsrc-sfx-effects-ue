#pragma once

#include "CoreMinimal.h"
#include "Engine/TriggerBox.h"
#include "GoldSrcAudioTypes.h"
#include "GoldSrcAudioTrigger.generated.h"

class UGoldSrcSubmixEffectPreset;
class USoundSubmix;

UCLASS(Blueprintable, BlueprintType)
class GOLDSRCAUDIO_API AGoldSrcAudioTrigger : public ATriggerBox
{
    GENERATED_BODY()

public:
    AGoldSrcAudioTrigger();

    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
    virtual void Tick(float DeltaSeconds) override;

    // Route the sounds to be processed to this submix. Each trigger owns one transient effect in its chain.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GoldSrc|Routing")
    USoundSubmix* TargetSubmix = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GoldSrc|Effect")
    FGoldSrcSubmixEffectSettings EffectSettings;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GoldSrc|Trigger", meta = (ClampMin = "0.0", UIMin = "0.0", UIMax = "5.0", Units = "Seconds"))
    float FadeInTime = 0.15f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GoldSrc|Trigger", meta = (ClampMin = "0.0", UIMin = "0.0", UIMax = "5.0", Units = "Seconds"))
    float FadeOutTime = 0.35f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GoldSrc|Trigger")
    bool bOnlyPlayerPawns = true;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Category = "GoldSrc|Runtime")
    UGoldSrcSubmixEffectPreset* RuntimeEffect = nullptr;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Category = "GoldSrc|Runtime")
    float CurrentAmount = 0.0f;

    UFUNCTION(BlueprintCallable, Category = "GoldSrc")
    void ApplyEffectSettings();

    UFUNCTION(BlueprintCallable, Category = "GoldSrc")
    void SetTargetSubmix(USoundSubmix* NewTargetSubmix);

    UFUNCTION(BlueprintCallable, Category = "GoldSrc")
    void ActivateEffect();

    UFUNCTION(BlueprintCallable, Category = "GoldSrc")
    void DeactivateEffect();

    UFUNCTION(BlueprintPure, Category = "GoldSrc")
    bool IsListenerInside() const;

protected:
    UFUNCTION()
    void HandleActorBeginOverlap(AActor* OverlappedActor, AActor* OtherActor);

    UFUNCTION()
    void HandleActorEndOverlap(AActor* OverlappedActor, AActor* OtherActor);

private:
    bool CanActivateForActor(const AActor* OtherActor) const;
    void RefreshOverlapState();
    void CreateRuntimeEffect();
    void DestroyRuntimeEffect();
    void SetTargetAmount(float NewTargetAmount);

    TSet<TWeakObjectPtr<AActor>> OverlappingActors;
    float TargetAmount = 0.0f;
};
