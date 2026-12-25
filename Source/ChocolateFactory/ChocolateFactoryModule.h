#pragma once

#include "Modules/ModuleManager.h"
#include "FGSchematic.h"
#include "FGResourceSinkSubsystem.h"
#include "Buildables/FGBuildableResourceSink.h"
#include "Buildables/FGBuildableResourceSinkShop.h"
#include "Patching/NativeHookManager.h"
#include "Subsystem/ChocolateSinkSubsystem.h"

DECLARE_LOG_CATEGORY_EXTERN(LogChocolateFactoryModule, Log, All);

class FChocolateFactoryModule : public FDefaultGameModuleImpl {
public:
	virtual bool IsGameModule() const override { return true; }
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;

private:
	FDelegateHandle PurchaseResourceSinkSchematicsHandle;
	FDelegateHandle CanAffordResourceSinkSchematicsHandle;
	FDelegateHandle GetCostOfSchematicsHandle;
	FDelegateHandle CalculateAccumulatedPointsPastIntervalHandle;
	FDelegateHandle SinkFactoryCollectInputHandle;
	FDelegateHandle SinkClaimCouponsHandle;
	FDelegateHandle ReturnUnclaimedCouponsHandle;

	//hooks
	static void PurchaseResourceSinkSchematicsHook(TCallScope<bool(*)(AFGBuildableResourceSinkShop*, UFGInventoryComponent*, TArray<TSubclassOf<UFGSchematic>>)>& func, AFGBuildableResourceSinkShop* shop, UFGInventoryComponent* playerInventory, TArray<TSubclassOf<UFGSchematic>> schematics);
	static void CanAffordResourceSinkSchematicsHook(TCallScope<bool(*)(const AFGResourceSinkSubsystem*, UFGInventoryComponent*, TArray<TSubclassOf<UFGSchematic>>)>& func, const AFGResourceSinkSubsystem* sinkSubsystem, UFGInventoryComponent* playerInventory, TArray<TSubclassOf<UFGSchematic>> schematics);
	static void GetCostOfSchematicsHook(TCallScope<int(*)(const AFGResourceSinkSubsystem*, TArray<TSubclassOf<UFGSchematic>>)> & func, const AFGResourceSinkSubsystem* sinkSubsystem, const TArray<TSubclassOf<UFGSchematic>>& schematics);
	static void CalculateAccumulatedPointsPastInterval(AFGResourceSinkSubsystem* sinkSubsystem);
	static void SinkFactoryCollectInputHook(TCallScope<void(*)(AFGBuildableResourceSink*)>& func, AFGBuildableResourceSink* sink);
	static void SinkClaimCouponsHook(TCallScope<int(*)(AFGBuildableResourceSink*, int)>& func, AFGBuildableResourceSink* sink, int numberOfCoupons);
	static void SinkReturnUnclaimedCouponsHook(TCallScope<void(*)(AFGBuildableResourceSink*)>& func, AFGBuildableResourceSink* sink);

	/* Returns the total golden ticket cost if the player can Afford it, otherwise -1 */
	static int GetAffordableGoldenTicketsForResourceSinkSchematics(const UWorld* world, const UFGInventoryComponent* playerInventory, const TArray<TSubclassOf<UFGSchematic>>& schematics);
	static int GetTicketCost(const TSubclassOf<UFGItemDescriptor> goldenCouponClass, const TArray<TSubclassOf<UFGSchematic>>& schematics);

	static TArray<TSubclassOf<UFGSchematic>> RemovedSchematicsThatDoneUseCostItem(const TSubclassOf<UFGItemDescriptor> costItemClass, const TArray<TSubclassOf<UFGSchematic>>& schematics);
};