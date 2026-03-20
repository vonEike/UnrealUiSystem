// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class ItemCourseV2 : ModuleRules
{
	public ItemCourseV2(ReadOnlyTargetRules Target) : base(Target)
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
			"GameplayTags",
			"DeveloperSettings",
			"CommonInput",
			"CommonUI",
			"PropertyPath"
		});
		
		if (Target.bBuildEditor)
		{
			PrivateDependencyModuleNames.AddRange(new string[]
			{
				"UnrealEd",
				"BlueprintGraph",
				"KismetCompiler"
			});
		}

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"ItemCourseV2",
			"ItemCourseV2/Variant_Platforming",
			"ItemCourseV2/Variant_Platforming/Animation",
			"ItemCourseV2/Variant_Combat",
			"ItemCourseV2/Variant_Combat/AI",
			"ItemCourseV2/Variant_Combat/Animation",
			"ItemCourseV2/Variant_Combat/Gameplay",
			"ItemCourseV2/Variant_Combat/Interfaces",
			"ItemCourseV2/Variant_Combat/UI",
			"ItemCourseV2/Variant_SideScrolling",
			"ItemCourseV2/Variant_SideScrolling/AI",
			"ItemCourseV2/Variant_SideScrolling/Gameplay",
			"ItemCourseV2/Variant_SideScrolling/Interfaces",
			"ItemCourseV2/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
