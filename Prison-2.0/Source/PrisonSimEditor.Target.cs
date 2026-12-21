// PrisonSimEditor.Target.cs
using UnrealBuildTool;
using System.Collections.Generic;

public class PrisonSimEditorTarget : TargetRules
{
	public PrisonSimEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;

		ExtraModuleNames.Add("PrisonSim");
	}
}
