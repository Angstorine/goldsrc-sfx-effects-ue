#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

GOLDSRCAUDIO_API DECLARE_LOG_CATEGORY_EXTERN(LogGoldSrcAudio, Log, All);

class FGoldSrcAudioModule final : public IModuleInterface
{
public:
    virtual void StartupModule() override;
    virtual void ShutdownModule() override;
};
