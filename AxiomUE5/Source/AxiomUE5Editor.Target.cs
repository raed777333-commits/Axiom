using UnrealBuildTool;
using System.Collections.Generic;

public class AxiomUE5EditorTarget : TargetRules
{
    public AxiomUE5EditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V6;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_7;
        ExtraModuleNames.Add("AxiomUE5");
    }
}
