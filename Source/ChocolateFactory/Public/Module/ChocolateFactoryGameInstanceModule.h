#pragma once

#include "CoreMinimal.h"
#include "FGBuildablePipelineFlowIndicator.h"

#include "Module/GameInstanceModule.h"
#include "Patching/NativeHookManager.h"
#include "Resources/FGItemDescriptor.h"

DECLARE_LOG_CATEGORY_EXTERN(LogChocolateFactoryGameInstanceModule, Log, All);

#include "ChocolateFactoryGameInstanceModule.generated.h"

/**
 * Blueprint implemented Mod Module
*/
UCLASS(Abstract, Blueprintable)
class CHOCOLATEFACTORY_API UChocolateFactoryGameInstanceModule : public UGameInstanceModule
{
	GENERATED_BODY()

public:
	UChocolateFactoryGameInstanceModule();

	virtual void DispatchLifecycleEvent(ELifecyclePhase Phase) override;

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TMap<TSubclassOf<UFGItemDescriptor>, TSubclassOf<UFGItemDescriptor>> PipelineIndicatorDescriptorOverrides;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TMap<TSubclassOf<AFGBuildable>, TSubclassOf<UFGFactorySkinActorData>> SkinOverrides;

private:
	UPROPERTY(Transient)
	TArray<TObjectPtr<AFGBuildable>> buildableCDOs;

	void ApplySkinOverrides();

	void PipelineFlowIndicatorUpdateVisualsHook(TCallScope<void(*)(AFGBuildablePipelineFlowIndicator*, float)>& func, AFGBuildablePipelineFlowIndicator* pipelineFlowIndicator, float dt);
};
