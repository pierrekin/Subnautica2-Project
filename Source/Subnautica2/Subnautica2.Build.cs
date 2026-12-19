// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Subnautica2 : ModuleRules
{
	public Subnautica2(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput" });

		PrivateDependencyModuleNames.AddRange(new string[] {  });

		if (Target.bBuildEditor)
		{
			PrivateDependencyModuleNames.Add("Takeout");
		}
	}
}
