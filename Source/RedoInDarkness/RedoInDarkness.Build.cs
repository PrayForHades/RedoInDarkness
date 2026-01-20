// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class RedoInDarkness : ModuleRules
{
	public RedoInDarkness(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { 
			"Core", 
			"CoreUObject", 
			"Engine", 
			"InputCore",
            "Slate",
            "HeadMountedDisplay", 
			"EnhancedInput",
			"Niagara",
			"NavigationSystem",
			"AIModule",
            "MotionTrajectory"
        });
	}
}
