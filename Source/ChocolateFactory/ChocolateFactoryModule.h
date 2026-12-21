#pragma once

#include "Modules/ModuleManager.h"
#include "FGSchematic.h"
#include "FGResourceSinkSubsystem.h"
#include "Buildables/FGBuildableResourceSinkShop.h"
#include "Subsystem/ChocolateSinkSubsystem.h"


class FChocolateFactoryModule : public FDefaultGameModuleImpl {
public:
	virtual bool IsGameModule() const override { return true; }
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;

private:
	FDelegateHandle PurchaseResourceSinkSchematicsHandle;
	FDelegateHandle CanAffordResourceSinkSchematicsHandle;
	FDelegateHandle GetCostOfSchematicsHandle;
	FDelegateHandle SinkFactoryCollectInputHandle;

	//hooks
	static void PurchaseResourceSinkSchematicsHook(TCallScope<bool(*)(AFGBuildableResourceSinkShop*, UFGInventoryComponent*, TArray<TSubclassOf<UFGSchematic>>)>& func, AFGBuildableResourceSinkShop* shop, UFGInventoryComponent* playerInventory, TArray<TSubclassOf<UFGSchematic>> schematics);
	static void CanAffordResourceSinkSchematicsHook(TCallScope<bool(*)(AFGResourceSinkSubsystem*, UFGInventoryComponent*, TArray<TSubclassOf<UFGSchematic>>)>& func, AFGResourceSinkSubsystem* sinkSubsystem, UFGInventoryComponent* playerInventory, TArray<TSubclassOf<UFGSchematic>> schematics);
	static void GetCostOfSchematicsHook(TCallScope<int(*)(const AFGResourceSinkSubsystem*, TArray<TSubclassOf<UFGSchematic>>)> & func, const AFGResourceSinkSubsystem* sinkSubsystem, const TArray<TSubclassOf<UFGSchematic>>& schematics);
	static void SinkFactoryCollectInputHook(TCallScope<void(*)(AFGBuildableResourceSink*)>& func, AFGBuildableResourceSink* self);

	/* Returns the total golden ticket cost if the player can Afford it, otherwise -1 */
	static int GetAffordableGoldenTicketsForResourceSinkSchematics(const UWorld* world, const UFGInventoryComponent* playerInventory, const TArray<TSubclassOf<UFGSchematic>>& schematics);
	static int GetTicketCost(const TSubclassOf<UFGItemDescriptor> goldenCouponClass, const TArray<TSubclassOf<UFGSchematic>>& schematics);

	static TArray<TSubclassOf<UFGSchematic>> RemovedSchematicsThatDoneUseCostItem(const TSubclassOf<UFGItemDescriptor> costItemClass, const TArray<TSubclassOf<UFGSchematic>>& schematics);
};