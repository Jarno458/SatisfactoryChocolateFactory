using UnrealBuildTool;

public class ChocolateFactory : ModuleRules
{
	public ChocolateFactory(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		CppStandard = CppStandardVersion.Cpp20;
		bUseUnity = false;
		OptimizeCode = CodeOptimization.Never;//CodeOptimization.InShippingBuildsOnly;

		PublicDependencyModuleNames.AddRange(["Core", "CoreUObject", "Engine", "NetCore", "UMG", "GameplayTags", "FactoryGame", "SML"]);
	}
}
