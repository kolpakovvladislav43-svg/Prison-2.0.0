// PrisonSim.Target.cs
using UnrealBuildTool;
using System.Collections.Generic;

public class PrisonSimTarget : TargetRules
{
	public PrisonSimTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;

		ExtraModuleNames.Add("PrisonSim");
	}
}
