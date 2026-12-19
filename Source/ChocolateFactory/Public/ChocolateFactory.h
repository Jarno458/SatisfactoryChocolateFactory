#pragma once

#include "CoreMinimal.h"
#include "FGBuildablePipelineFlowIndicator.h"
#include "Buildables/FGBuildableResourceSink.h"
#include "Hologram/FGHologram.h"
#include "Modules/ModuleManager.h"
#include "Patching/NativeHookManager.h"

DECLARE_LOG_CATEGORY_EXTERN(LogChocolateFactoryModule, Log, All);

class FChocolateFactoryModule : public IModuleInterface
{
public:
	/** IModuleInterface implementation */
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;

private:
	static TSubclassOf<UFGItemDescriptor> DubaiChoco;
	static TSubclassOf<UFGItemDescriptor> DubaiChocoFakeGass;

private:
	FDelegateHandle hologramCheckCanAffordHandle;
	FDelegateHandle pipelineFlowIndicatorGetFluidDescriptorHandle;

	static void CheckCanAffordHook(TCallScope<void(*)(AFGHologram*, UFGInventoryComponent*)>& func, AFGHologram* hologram, const UFGInventoryComponent* inventory);

	static void PipelineFlowIndicatorUpdateVisualsHook(TCallScope<void(*)(AFGBuildablePipelineFlowIndicator*, float)>& func, AFGBuildablePipelineFlowIndicator* pipelineFlowIndicator, float dt);

};