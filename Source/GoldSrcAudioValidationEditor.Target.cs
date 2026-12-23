using UnrealBuildTool;
using System.Collections.Generic;

public class GoldSrcAudioValidationEditorTarget : TargetRules
{
    public GoldSrcAudioValidationEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V2;
        ExtraModuleNames.Add("GoldSrcAudioValidation");
    }
}
