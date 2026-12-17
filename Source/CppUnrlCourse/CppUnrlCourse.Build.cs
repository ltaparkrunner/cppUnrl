// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class CppUnrlCourse : ModuleRules
{
	public CppUnrlCourse(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate",
            "NavigationSystem"
        });

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"CppUnrlCourse",
			"CppUnrlCourse/Variant_Platforming",
			"CppUnrlCourse/Variant_Platforming/Animation",
			"CppUnrlCourse/Variant_Combat",
			"CppUnrlCourse/Variant_Combat/AI",
			"CppUnrlCourse/Variant_Combat/Animation",
			"CppUnrlCourse/Variant_Combat/Gameplay",
			"CppUnrlCourse/Variant_Combat/Interfaces",
			"CppUnrlCourse/Variant_Combat/UI",
			"CppUnrlCourse/Variant_SideScrolling",
			"CppUnrlCourse/Variant_SideScrolling/AI",
			"CppUnrlCourse/Variant_SideScrolling/Gameplay",
			"CppUnrlCourse/Variant_SideScrolling/Interfaces",
			"CppUnrlCourse/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
