using UnrealBuildTool;

public class AxiomDriveLegends : ModuleRules
{
	public AxiomDriveLegends(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(new string[] { 
			"Core", 
			"CoreUObject", 
			"Engine", 
			"InputCore", 
			"EnhancedInput",
            // Procedural Content Generation
            "PCG",
            // Landscape and Water
            "Landmass",
            "Landscape",
            "Water",
            "Foliage",
            // HTTP for AI subsystem
            "HTTP",
            "Json",
            "JsonUtilities",
            // Physics
            "ChaosVehicles",
            "PhysicsCore"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { 
            "Slate", 
            "SlateCore",
            "UMG",
            "OnlineSubsystem",
            "OnlineSubsystemUtils"
        });

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });
		
		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
