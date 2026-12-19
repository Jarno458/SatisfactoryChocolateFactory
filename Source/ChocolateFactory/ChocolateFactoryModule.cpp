#include "ChocolateFactoryModule.h"
#include "Logging/StructuredLog.h"
#include "Patching/NativeHookManager.h"
#include "FGConstructDisqualifier.h"
#include "FGInventoryComponent.h"

#define LOCTEXT_NAMESPACE "FChocolateFactoryModule"

DEFINE_LOG_CATEGORY(LogChocolateFactoryModule);

void FChocolateFactoryModule::StartupModule()
{
	if (!WITH_EDITOR)
	{
		hologramCheckCanAffordHandle = SUBSCRIBE_UOBJECT_METHOD(AFGHologram, CheckCanAfford, CheckCanAffordHook);
	}
}

void FChocolateFactoryModule::ShutdownModule()
{
	if (!WITH_EDITOR)
	{
		if (hologramCheckCanAffordHandle.IsValid())
			UNSUBSCRIBE_UOBJECT_METHOD(AFGHologram, CheckCanAfford, hologramCheckCanAffordHandle);
	}
}

void FChocolateFactoryModule::CheckCanAffordHook(TCallScope<void(*)(AFGHologram*, UFGInventoryComponent*)>& func, AFGHologram* hologram, const UFGInventoryComponent* inventory) {
	/*if (!IsValid(hologram) || !IsValid(inventory)) {
		UE_LOGFMT(LogChocolateFactoryModule, Error, "AFGHologram::CheckCanAfford() - hologram or inventory is not valid! FALLBACK to original function");
		return;
	}

	//func.Cancel();

	TArray<FItemAmount> costs = hologram->GetCost(true);

	//don't use hologram->HasAuthority() as its true on pure clients
	if (inventory->HasAuthority())
	{
		TArray<TSubclassOf<UFGConstructDisqualifier>> disqualifiers;
		hologram->GetConstructDisqualifiers(disqualifiers);


	}*/
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FChocolateFactoryModule, ChocolateFactory)