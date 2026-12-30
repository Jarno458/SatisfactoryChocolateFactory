#include "ChocolateFactoryModule.h"

#include "ChocolateResourceSinkComponent.h"
#include "LightweightLoadFix.h"
#include "ModLoading/PluginModuleLoader.h"
#include "Module/ChocolateFactoryGameInstanceModule.h"

IMPLEMENT_GAME_MODULE(FChocolateFactoryModule, ChocolateFactory);
DEFINE_LOG_CATEGORY(LogChocolateFactoryModule);

TMap<TSubclassOf<UFGItemDescriptor>, TSubclassOf<UFGItemDescriptor>> FChocolateFactoryModule::PipelineIndicatorDescriptorOverrides;

void FChocolateFactoryModule::StartupModule()
{
	if (!WITH_EDITOR)
	{
		InstallLightweightLoadFix();

		PurchaseResourceSinkSchematicsHandle = SUBSCRIBE_UOBJECT_METHOD(AFGBuildableResourceSinkShop, PurchaseResourceSinkSchematics, PurchaseResourceSinkSchematicsHook);
		CanAffordResourceSinkSchematicsHandle = SUBSCRIBE_UOBJECT_METHOD(AFGResourceSinkSubsystem, CanAffordResourceSinkSchematics, CanAffordResourceSinkSchematicsHook);
		GetCostOfSchematicsHandle = SUBSCRIBE_UOBJECT_METHOD(AFGResourceSinkSubsystem, GetCostOfSchematics, GetCostOfSchematicsHook);
		CalculateAccumulatedPointsPastIntervalHandle = SUBSCRIBE_UOBJECT_METHOD_AFTER(AFGResourceSinkSubsystem, CalculateAccumulatedPointsPastInterval, CalculateAccumulatedPointsPastInterval);
		SinkFactoryCollectInputHandle = SUBSCRIBE_UOBJECT_METHOD(AFGBuildableResourceSink, Factory_CollectInput_Implementation, SinkFactoryCollectInputHook);
		SinkClaimCouponsHandle = SUBSCRIBE_UOBJECT_METHOD(AFGBuildableResourceSink, ClaimCoupons, SinkClaimCouponsHook);
		ReturnUnclaimedCouponsHandle = SUBSCRIBE_UOBJECT_METHOD(AFGBuildableResourceSink, ReturnUnclaimedCoupons, SinkReturnUnclaimedCouponsHook);
		PipeUpdateVisualsHandle = SUBSCRIBE_UOBJECT_METHOD(AFGBuildablePipelineFlowIndicator, UpdateVisuals, PipeUpdateVisualsHook);
	}
}

void FChocolateFactoryModule::ShutdownModule()
{
	if (!WITH_EDITOR)
	{
		if (PurchaseResourceSinkSchematicsHandle.IsValid())
			UNSUBSCRIBE_UOBJECT_METHOD(AFGBuildableResourceSinkShop, PurchaseResourceSinkSchematics, PurchaseResourceSinkSchematicsHandle);
		if (CanAffordResourceSinkSchematicsHandle.IsValid())
			UNSUBSCRIBE_UOBJECT_METHOD(AFGResourceSinkSubsystem, CanAffordResourceSinkSchematics, CanAffordResourceSinkSchematicsHandle);
		if (GetCostOfSchematicsHandle.IsValid())
			UNSUBSCRIBE_UOBJECT_METHOD(AFGResourceSinkSubsystem, GetCostOfSchematics, GetCostOfSchematicsHandle);
		if (SinkFactoryCollectInputHandle.IsValid())
			UNSUBSCRIBE_UOBJECT_METHOD(AFGBuildableResourceSink, Factory_CollectInput_Implementation, SinkFactoryCollectInputHandle);
		if (CalculateAccumulatedPointsPastIntervalHandle.IsValid())
			UNSUBSCRIBE_UOBJECT_METHOD(AFGResourceSinkSubsystem, CalculateAccumulatedPointsPastInterval, CalculateAccumulatedPointsPastIntervalHandle);
		if (SinkClaimCouponsHandle.IsValid())
			UNSUBSCRIBE_UOBJECT_METHOD(AFGBuildableResourceSink, ClaimCoupons, SinkClaimCouponsHandle);
		if (ReturnUnclaimedCouponsHandle.IsValid())
			UNSUBSCRIBE_UOBJECT_METHOD(AFGBuildableResourceSink, ReturnUnclaimedCoupons, ReturnUnclaimedCouponsHandle);
		if (PipeUpdateVisualsHandle.IsValid())
			UNSUBSCRIBE_UOBJECT_METHOD(AFGBuildablePipelineFlowIndicator, UpdateVisuals, PipeUpdateVisualsHandle);
	}
}

void FChocolateFactoryModule::PurchaseResourceSinkSchematicsHook(TCallScope<bool(*)(AFGBuildableResourceSinkShop*, UFGInventoryComponent*, TArray<TSubclassOf<UFGSchematic>>)>& func, AFGBuildableResourceSinkShop* shop, UFGInventoryComponent* playerInventory, TArray<TSubclassOf<UFGSchematic>> schematics)
{
	UE_LOGFMT(LogChocolateFactoryModule, Display, "AFGBuildableResourceSinkShop::PurchaseResourceSinkSchematics()");

	if (!IsValid(shop) || !IsValid(playerInventory)) {
		UE_LOGFMT(LogChocolateFactoryModule, Error, "AFGBuildableResourceSinkShop::PurchaseResourceSinkSchematics() - shop or inventory is not valid");
		return;
	}

	if (!shop->HasAuthority())
	{
		UE_LOGFMT(LogChocolateFactoryModule, Error, "AFGBuildableResourceSinkShop::PurchaseResourceSinkSchematics() - called from client");
		return;
	}

	int affordableGoldenTicketCost = GetAffordableGoldenTicketsForResourceSinkSchematics(shop->GetWorld(), playerInventory, schematics);
	if (affordableGoldenTicketCost < 0)
	{
		UE_LOGFMT(LogChocolateFactoryModule, Display, "AFGBuildableResourceSinkShop::PurchaseResourceSinkSchematics() - not enough golden tickets!");
		func.Override(false);
		return;
	}

	AChocolateSinkSubsystem* ChocolateSinkSubsystem = AChocolateSinkSubsystem::Get(shop->GetWorld());
	if (!IsValid(ChocolateSinkSubsystem))
	{
		UE_LOGFMT(LogChocolateFactoryModule, Error, "AFGBuildableResourceSinkShop::PurchaseResourceSinkSchematics() - ChocolateSinkSubsystem is not valid");
		return;
	}

	bool purchased = func(shop, playerInventory, schematics);

	if (purchased)
	{
		UE_LOGFMT(LogChocolateFactoryModule, Display, "AFGBuildableResourceSinkShop::PurchaseResourceSinkSchematics() - purchase successful");
		playerInventory->Remove(ChocolateSinkSubsystem->GetGoldenCouponClass(), affordableGoldenTicketCost);
	}
	else
	{
		UE_LOGFMT(LogChocolateFactoryModule, Warning, "AFGBuildableResourceSinkShop::PurchaseResourceSinkSchematics() - purchase failed");
	}

	func.Override(purchased);
}

void FChocolateFactoryModule::CanAffordResourceSinkSchematicsHook(TCallScope<bool(*)(const AFGResourceSinkSubsystem*, UFGInventoryComponent*, TArray<TSubclassOf<UFGSchematic>>)>& func, const AFGResourceSinkSubsystem* sinkSubsystem, UFGInventoryComponent* playerInventory, TArray<TSubclassOf<UFGSchematic>> schematics)
{
	if (!IsValid(sinkSubsystem) || !IsValid(playerInventory)) {
		UE_LOGFMT(LogChocolateFactoryModule, Error, "AFGResourceSinkSubsystem::CanAffordResourceSinkSchematics() - sink subsystem or inventory is not valid");
		return;
	}

	if (GetAffordableGoldenTicketsForResourceSinkSchematics(sinkSubsystem->GetWorld(), playerInventory, schematics) < 0)
	{
		UE_LOGFMT(LogChocolateFactoryModule, Warning, "AFGResourceSinkSubsystem::CanAffordResourceSinkSchematics() - not enough golden tickets!");
		func.Override(false);
		return;
	}

	TArray<TSubclassOf<UFGSchematic>> normalSchematics = RemovedSchematicsThatDoneUseCostItem(sinkSubsystem->GetCouponClass(), schematics);

	func.Override(func(sinkSubsystem, playerInventory, normalSchematics));
}

void FChocolateFactoryModule::GetCostOfSchematicsHook(TCallScope<int(*)(const AFGResourceSinkSubsystem*, TArray<TSubclassOf<UFGSchematic>>)>& func, const AFGResourceSinkSubsystem* sinkSubsystem, const TArray<TSubclassOf<UFGSchematic>>& schematics)
{
	if (!IsValid(sinkSubsystem))
	{
		UE_LOGFMT(LogChocolateFactoryModule, Error, "GetCostOfSchematicsHook() - SinkSubsystem is not valid");
		return;
	}

	TArray<TSubclassOf<UFGSchematic>> normalSchematics = RemovedSchematicsThatDoneUseCostItem(sinkSubsystem->GetCouponClass(), schematics);

	func.Override(func(sinkSubsystem, normalSchematics));
}

int FChocolateFactoryModule::GetAffordableGoldenTicketsForResourceSinkSchematics(const UWorld* world, const UFGInventoryComponent* playerInventory, const TArray<TSubclassOf<UFGSchematic>>& schematics)
{
	if (!IsValid(world))
	{
		UE_LOGFMT(LogChocolateFactoryModule, Error, "GetAffordableGoldenTicketsForResourceSinkSchematics() - World is not valid");
		return -1;
	}

	AChocolateSinkSubsystem* ChocolateSinkSubsystem = AChocolateSinkSubsystem::Get(world);
	if (!IsValid(ChocolateSinkSubsystem))
	{
		UE_LOGFMT(LogChocolateFactoryModule, Error, "GetAffordableGoldenTicketsForResourceSinkSchematics() - ChocolateSinkSubsystem is not valid");
		return -1;
	}

	TSubclassOf<UFGItemDescriptor> goldenCouponClass = ChocolateSinkSubsystem->GetGoldenCouponClass();
	if (!IsValid(goldenCouponClass))
	{
		UE_LOGFMT(LogChocolateFactoryModule, Error, "GetAffordableGoldenTicketsForResourceSinkSchematics() - GoldenCouponClass is not valid");
		return -1;
	}

	int totalGoldenTicketCost = GetTicketCost(goldenCouponClass, schematics);
	int ownedGoldenTickets = playerInventory->GetNumItems(goldenCouponClass);

	return totalGoldenTicketCost <= ownedGoldenTickets ? totalGoldenTicketCost : -1;
}

int FChocolateFactoryModule::GetTicketCost(const TSubclassOf<UFGItemDescriptor> costItemClass, const TArray<TSubclassOf<UFGSchematic>>& schematics)
{
	if (!IsValid(costItemClass))
	{
		UE_LOGFMT(LogChocolateFactoryModule, Error, "GetTicketCost() - CostItemClass is not valid");
		return 0;
	}

	int totalGoldenTicketCost = 0;
	for (const TSubclassOf<UFGSchematic>& schematic : schematics)
	{
		TArray<FItemAmount> costs = UFGSchematic::GetCost(schematic);
		if (costs.Num() > 0)
		{
			TSubclassOf<UFGItemDescriptor> itemDescriptor = costs[0].ItemClass;
			if (IsValid(itemDescriptor) && itemDescriptor == costItemClass)
			{
				totalGoldenTicketCost += costs[0].Amount;
			}
		}
	}

	return totalGoldenTicketCost;
}

TArray<TSubclassOf<UFGSchematic>> FChocolateFactoryModule::RemovedSchematicsThatDoneUseCostItem(const TSubclassOf<UFGItemDescriptor> costItemClass, const TArray<TSubclassOf<UFGSchematic>>& schematics) {
	if (!IsValid(costItemClass))
	{
		UE_LOGFMT(LogChocolateFactoryModule, Error, "RemovedSchematicsThatDoneUseCostItem() - CostItemClass is not valid");
		return TArray<TSubclassOf<UFGSchematic>>();
	}

	TArray<TSubclassOf<UFGSchematic>> filteredSchematics;

	for (const TSubclassOf<UFGSchematic>& schematic : schematics)
	{
		TArray<FItemAmount> costs = UFGSchematic::GetCost(schematic);
		if (costs.Num() > 0)
		{
			TSubclassOf<UFGItemDescriptor> itemDescriptor = costs[0].ItemClass;
			if (IsValid(itemDescriptor) && itemDescriptor == costItemClass)
			{
				filteredSchematics.Add(schematic);
			}
		}
	}

	return filteredSchematics;
}

void FChocolateFactoryModule::SinkFactoryCollectInputHook(TCallScope<void(*)(AFGBuildableResourceSink*)>& func, AFGBuildableResourceSink* sink)
{
	if (!IsValid(sink) || !sink->HasAuthority())
		return;

	UChocolateResourceSinkComponent* ChocolateResourceSinkComponent = UChocolateResourceSinkComponent::Get(sink);
	if (!IsValid(ChocolateResourceSinkComponent))
	{
		UE_LOGFMT(LogChocolateFactoryModule, Error, "SinkFactoryCollectInputHook() - ChocolateResourceSinkComponent is not valid");
		return;
	}

	ChocolateResourceSinkComponent->FactoryCollectInput();
}

void FChocolateFactoryModule::SinkClaimCouponsHook(TCallScope<int(*)(AFGBuildableResourceSink*, int)>& func, AFGBuildableResourceSink* sink, int numOfCoupons)
{
	if (!IsValid(sink) || !sink->HasAuthority())
		return;

	UFGInventoryComponent* inventory = sink->GetCouponInventory();
	AChocolateSinkSubsystem* ChocolateSinkSubsystem = AChocolateSinkSubsystem::Get(sink->GetWorld());

	if (!IsValid(ChocolateSinkSubsystem) || !IsValid(inventory) || !inventory->IsEmpty())
		return;

	if (FMath::RandRange(1, 10) == 1)
	{
		FInventoryItem coalItem = FInventoryItem(ChocolateSinkSubsystem->CoalClass);
		inventory->SetAllowedItemOnIndex(0, ChocolateSinkSubsystem->CoalClass);
		inventory->AddItem(coalItem);

		func.Override(1);
	}
	else
	{
		int NumberOfGoldenTickets = ChocolateSinkSubsystem->SinkPoints.TotalGoldenTickets;

		if (NumberOfGoldenTickets > 0)
		{
			FInventoryStack goldenTickets = ChocolateSinkSubsystem->ClaimGoldenTickets();
			inventory->SetAllowedItemOnIndex(0, ChocolateSinkSubsystem->GoldenCouponClass);
			inventory->AddStack(goldenTickets);

			func.Override(goldenTickets.NumItems);
		}
		else
		{
			AFGResourceSinkSubsystem* sinkSubsystem = AFGResourceSinkSubsystem::Get(sink->GetWorld());
			if (!IsValid(sinkSubsystem))
			{
				UE_LOGFMT(LogChocolateFactoryModule, Error, "SinkClaimCouponsHook() - SinkSubsystem is not valid");
				return;
			}

			inventory->SetAllowedItemOnIndex(0, sinkSubsystem->GetCouponClass());
		}
	}
}

void FChocolateFactoryModule::SinkReturnUnclaimedCouponsHook(TCallScope<void(*)(AFGBuildableResourceSink*)>& func, AFGBuildableResourceSink* sink)
{
	if (!IsValid(sink) || !sink->HasAuthority())
		return;

	UFGInventoryComponent* inventory = sink->GetCouponInventory();
	AChocolateSinkSubsystem* ChocolateSinkSubsystem = AChocolateSinkSubsystem::Get(sink->GetWorld());
	AFGResourceSinkSubsystem* sinkSubsystem = AFGResourceSinkSubsystem::Get(sink->GetWorld());

	if (!IsValid(ChocolateSinkSubsystem) || !IsValid(sinkSubsystem) || !IsValid(inventory) || inventory->IsEmpty())
		return;

	TSubclassOf<UFGItemDescriptor> allowedItemClass = inventory->GetAllowedItemOnIndex(0);

	if (allowedItemClass == sinkSubsystem->GetCouponClass())
		return;

	int numberOfGoldenTickets = inventory->GetNumItems(ChocolateSinkSubsystem->GoldenCouponClass);

	if (numberOfGoldenTickets > 0)
		ChocolateSinkSubsystem->ReturnTickets(numberOfGoldenTickets);

	inventory->RemoveAllFromIndex(0);
	inventory->SetAllowedItemOnIndex(0, sinkSubsystem->GetCouponClass());

	func.Cancel();
}

void FChocolateFactoryModule::PipeUpdateVisualsHook(TCallScope<void(*)(AFGBuildablePipelineFlowIndicator*, float)>& func, AFGBuildablePipelineFlowIndicator* pipe, float dt)
{
	if (!IsValid(pipe)) {
		return;
	}

	//value cached as retrieval causes major FPS loss
	if (PipelineIndicatorDescriptorOverrides.IsEmpty())
	{
		UChocolateFactoryGameInstanceModule* chocolateFactoryGameInstanceModule = GetGameInstanceModule();
		if (IsValid(chocolateFactoryGameInstanceModule)) {
			PipelineIndicatorDescriptorOverrides = chocolateFactoryGameInstanceModule->PipelineIndicatorDescriptorOverrides;
		}
	}

	TSubclassOf<UFGItemDescriptor> fluidDescriptor = pipe->GetmFluidDescriptor();
	if (PipelineIndicatorDescriptorOverrides.Contains(fluidDescriptor)) {
		pipe->SetmFluidDescriptor(PipelineIndicatorDescriptorOverrides[fluidDescriptor]);
	}
}

void FChocolateFactoryModule::CalculateAccumulatedPointsPastInterval(AFGResourceSinkSubsystem* sink)
{
	if (!IsValid(sink) || !sink->HasAuthority())
		return;

	AChocolateSinkSubsystem* ChocolateSinkSubsystem = AChocolateSinkSubsystem::Get(sink->GetWorld());
	if (!IsValid(ChocolateSinkSubsystem))
	{
		UE_LOGFMT(LogChocolateFactoryModule, Error, "AFGBuildableResourceSinkShop::CalculateAccumulatedPointsPastInterval() - ChocolateSinkSubsystem is not valid");
		return;
	}

	ChocolateSinkSubsystem->CalculateAccumulatedPointsPastInterval();
}

UChocolateFactoryGameInstanceModule* FChocolateFactoryModule::GetGameInstanceModule()
{
	TArray<FDiscoveredModule> modules = FPluginModuleLoader::FindRootModulesOfType(UChocolateFactoryGameInstanceModule::StaticClass());
	if (modules.Num() != 1)
		return nullptr;

	TSubclassOf<UChocolateFactoryGameInstanceModule> chocolateGameInstanceClass = modules[0].ModuleClass.Get();

	return chocolateGameInstanceClass->GetDefaultObject<UChocolateFactoryGameInstanceModule>();
}