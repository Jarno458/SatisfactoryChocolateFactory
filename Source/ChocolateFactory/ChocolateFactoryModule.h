#pragma once

#include "CoreMinimal.h"
#include "FGBuildablePipelineFlowIndicator.h"
#include "Buildables/FGBuildableResourceSink.h"
#include "Hologram/FGHologram.h"
#include "Patching/NativeHookManager.h"

DECLARE_LOG_CATEGORY_EXTERN(LogChocolateFactoryModule, Log, All);

class FChocolateFactoryModule : public IModuleInterface
{
public:
	/** IModuleInterface implementation */
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;

private:
	FDelegateHandle hologramCheckCanAffordHandle;

	static void CheckCanAffordHook(TCallScope<void(*)(AFGHologram*, UFGInventoryComponent*)>& func, AFGHologram* hologram, const UFGInventoryComponent* inventory);
};