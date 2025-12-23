// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class JingZiQi : ModuleRules
{
	public JingZiQi(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine","UMG", "Slate", "SlateCore", "InputCore", "EnhancedInput" });

		PrivateDependencyModuleNames.AddRange(new string[] { "NetCore",     
            "GameplayTags" });

        // Uncomment if you are using Slate UI
        // PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

        // Uncomment if you are using online features
        // PrivateDependencyModuleNames.Add("OnlineSubsystem");

        bEnableExceptions = true;
        bUseRTTI = true;

    }
}
