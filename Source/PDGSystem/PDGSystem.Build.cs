// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class PDGSystem : ModuleRules
{
	public PDGSystem(ReadOnlyTargetRules Target) : base(Target)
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
			"Slate"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"PDGSystem",
			"PDGSystem/Variant_Platforming",
			"PDGSystem/Variant_Platforming/Animation",
			"PDGSystem/Variant_Combat",
			"PDGSystem/Variant_Combat/AI",
			"PDGSystem/Variant_Combat/Animation",
			"PDGSystem/Variant_Combat/Gameplay",
			"PDGSystem/Variant_Combat/Interfaces",
			"PDGSystem/Variant_Combat/UI",
			"PDGSystem/Variant_SideScrolling",
			"PDGSystem/Variant_SideScrolling/AI",
			"PDGSystem/Variant_SideScrolling/Gameplay",
			"PDGSystem/Variant_SideScrolling/Interfaces",
			"PDGSystem/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
