#include "ChocolateFactory.h"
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
		DubaiChoco = LoadClass<UFGItemDescriptor>(nullptr, TEXT("/ChocolateFactory/Parts/Desc_DubaiChocolate.Desc_DubaiChocolate_C"));
		DubaiChocoFakeGass = LoadClass<UFGItemDescriptor>(nullptr, TEXT("/ChocolateFactory/Parts/Desc_DubaiChocolate_FakeGas.Desc_DubaiChocolate_FakeGas_C"));

		hologramCheckCanAffordHandle = SUBSCRIBE_UOBJECT_METHOD(AFGHologram, CheckCanAfford, CheckCanAffordHook);
		pipelineFlowIndicatorGetFluidDescriptorHandle = SUBSCRIBE_UOBJECT_METHOD(AFGBuildablePipelineFlowIndicator, UpdateVisuals, PipelineFlowIndicatorUpdateVisualsHook);
	}
}

void FChocolateFactoryModule::ShutdownModule()
{
	if (!WITH_EDITOR)
	{
		if (hologramCheckCanAffordHandle.IsValid())
			UNSUBSCRIBE_UOBJECT_METHOD(AFGHologram, CheckCanAfford, hologramCheckCanAffordHandle);
		  
		if (pipelineFlowIndicatorGetFluidDescriptorHandle.IsValid())
			UNSUBSCRIBE_UOBJECT_METHOD(AFGBuildablePipelineFlowIndicator, UpdateVisuals, pipelineFlowIndicatorGetFluidDescriptorHandle);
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

TSubclassOf<UFGItemDescriptor> FChocolateFactoryModule::DubaiChoco = nullptr;
TSubclassOf<UFGItemDescriptor> FChocolateFactoryModule::DubaiChocoFakeGass = nullptr;

void FChocolateFactoryModule::PipelineFlowIndicatorUpdateVisualsHook(TCallScope<void(*)(AFGBuildablePipelineFlowIndicator*, float)>& func, AFGBuildablePipelineFlowIndicator* pipelineFlowIndicator, float dt)
{
	if (pipelineFlowIndicator->GetmFluidDescriptor() == DubaiChoco)
		pipelineFlowIndicator->SetmFluidDescriptor(DubaiChocoFakeGass);
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FChocolateFactoryModule, ChocolateFactory)