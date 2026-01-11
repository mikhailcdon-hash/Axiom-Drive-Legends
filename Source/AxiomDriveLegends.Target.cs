using UnrealBuildTool;
using System.Collections.Generic;

public class AxiomDriveLegendsTarget : TargetRules
{
	public AxiomDriveLegendsTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V6;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("AxiomDriveLegends");
	}
}
