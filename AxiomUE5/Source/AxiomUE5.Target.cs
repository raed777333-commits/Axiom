using UnrealBuildTool;
using System.Collections.Generic;

public class AxiomUE5Target : TargetRules
{
    public AxiomUE5Target(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V6;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_7;
        ExtraModuleNames.Add("AxiomUE5");
    }
}
