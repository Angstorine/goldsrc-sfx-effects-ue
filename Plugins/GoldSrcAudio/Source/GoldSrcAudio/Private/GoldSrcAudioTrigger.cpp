#include "GoldSrcAudioTrigger.h"

#include "GameFramework/Pawn.h"
#include "GoldSrcAudioModule.h"
#include "GoldSrcSubmixEffect.h"
#include "AudioMixerBlueprintLibrary.h"
#include "Sound/SoundSubmix.h"

AGoldSrcAudioTrigger::AGoldSrcAudioTrigger()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.bStartWithTickEnabled = false;
    SetActorTickEnabled(false);
}

void AGoldSrcAudioTrigger::BeginPlay()
{
    Super::BeginPlay();

    OnActorBeginOverlap.AddDynamic(this, &AGoldSrcAudioTrigger::HandleActorBeginOverlap);
    OnActorEndOverlap.AddDynamic(this, &AGoldSrcAudioTrigger::HandleActorEndOverlap);
    CreateRuntimeEffect();

    TArray<AActor*> InitialOverlaps;
    GetOverlappingActors(InitialOverlaps);
    for (AActor* Actor : InitialOverlaps)
    {
        if (CanActivateForActor(Actor))
            OverlappingActors.Add(Actor);
    }
    RefreshOverlapState();
}

void AGoldSrcAudioTrigger::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    OnActorBeginOverlap.RemoveDynamic(this, &AGoldSrcAudioTrigger::HandleActorBeginOverlap);
    OnActorEndOverlap.RemoveDynamic(this, &AGoldSrcAudioTrigger::HandleActorEndOverlap);
    DestroyRuntimeEffect();
    OverlappingActors.Empty();
    Super::EndPlay(EndPlayReason);
}

void AGoldSrcAudioTrigger::CreateRuntimeEffect()
{
    if (RuntimeEffect)
        return;
    if (!TargetSubmix)
    {
        UE_LOG(LogGoldSrcAudio, Warning,
               TEXT("%s has no Target Submix. Assign a Sound Submix routed from the sounds you want to process."),
               *GetName());
        return;
    }

    RuntimeEffect = NewObject<UGoldSrcSubmixEffectPreset>(this, NAME_None, RF_Transient);
    RuntimeEffect->Settings = EffectSettings;
    RuntimeEffect->Settings.Amount = CurrentAmount;
    UAudioMixerBlueprintLibrary::AddSubmixEffect(this, TargetSubmix, RuntimeEffect);
}

void AGoldSrcAudioTrigger::DestroyRuntimeEffect()
{
    if (RuntimeEffect && TargetSubmix)
        UAudioMixerBlueprintLibrary::RemoveSubmixEffect(this, TargetSubmix, RuntimeEffect);
    RuntimeEffect = nullptr;
}

bool AGoldSrcAudioTrigger::CanActivateForActor(const AActor* OtherActor) const
{
    if (!OtherActor)
        return false;
    if (!bOnlyPlayerPawns)
        return true;

    const APawn* Pawn = Cast<APawn>(OtherActor);
    return Pawn && Pawn->IsPlayerControlled() && Pawn->IsLocallyControlled();
}

void AGoldSrcAudioTrigger::HandleActorBeginOverlap(AActor* OverlappedActor, AActor* OtherActor)
{
    if (CanActivateForActor(OtherActor))
    {
        OverlappingActors.Add(OtherActor);
        RefreshOverlapState();
    }
}

void AGoldSrcAudioTrigger::HandleActorEndOverlap(AActor* OverlappedActor, AActor* OtherActor)
{
    OverlappingActors.Remove(OtherActor);
    RefreshOverlapState();
}

void AGoldSrcAudioTrigger::RefreshOverlapState()
{
    for (auto It = OverlappingActors.CreateIterator(); It; ++It)
    {
        if (!It->IsValid())
            It.RemoveCurrent();
    }
    SetTargetAmount(OverlappingActors.Num() > 0 ? 1.0f : 0.0f);
}

void AGoldSrcAudioTrigger::SetTargetAmount(float NewTargetAmount)
{
    TargetAmount = FMath::Clamp(NewTargetAmount, 0.0f, 1.0f);
    if (RuntimeEffect)
        SetActorTickEnabled(true);
}

void AGoldSrcAudioTrigger::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!RuntimeEffect)
    {
        SetActorTickEnabled(false);
        return;
    }

    const float FadeTime = TargetAmount > CurrentAmount ? FadeInTime : FadeOutTime;
    if (FadeTime <= 0.0f)
        CurrentAmount = TargetAmount;
    else
        CurrentAmount = FMath::FInterpConstantTo(CurrentAmount, TargetAmount, DeltaSeconds, 1.0f / FadeTime);

    if (FMath::IsNearlyEqual(CurrentAmount, TargetAmount, 0.0001f))
        CurrentAmount = TargetAmount;

    RuntimeEffect->SetAmount(CurrentAmount);
    if (CurrentAmount == TargetAmount)
        SetActorTickEnabled(false);
}

void AGoldSrcAudioTrigger::ApplyEffectSettings()
{
    if (!RuntimeEffect)
        return;
    FGoldSrcSubmixEffectSettings NewSettings = EffectSettings;
    NewSettings.Amount = CurrentAmount;
    RuntimeEffect->SetSettings(NewSettings);
}

void AGoldSrcAudioTrigger::SetTargetSubmix(USoundSubmix* NewTargetSubmix)
{
    if (TargetSubmix == NewTargetSubmix)
        return;

    DestroyRuntimeEffect();
    TargetSubmix = NewTargetSubmix;
    if (HasActorBegunPlay())
        CreateRuntimeEffect();
}

void AGoldSrcAudioTrigger::ActivateEffect()
{
    SetTargetAmount(1.0f);
}

void AGoldSrcAudioTrigger::DeactivateEffect()
{
    SetTargetAmount(0.0f);
}

bool AGoldSrcAudioTrigger::IsListenerInside() const
{
    return OverlappingActors.Num() > 0;
}
