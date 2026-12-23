using UnrealBuildTool;

public class GoldSrcAudioValidation : ModuleRules
{
    public GoldSrcAudioValidation(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine" });
    }
}
