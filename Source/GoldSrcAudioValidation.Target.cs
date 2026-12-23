using UnrealBuildTool;
using System.Collections.Generic;

public class GoldSrcAudioValidationTarget : TargetRules
{
    public GoldSrcAudioValidationTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V2;
        ExtraModuleNames.Add("GoldSrcAudioValidation");
    }
}
