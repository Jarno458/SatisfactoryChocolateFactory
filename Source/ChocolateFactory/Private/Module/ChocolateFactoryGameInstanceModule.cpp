#include "Module/ChocolateFactoryGameInstanceModule.h"
#include "Logging/StructuredLog.h"


DEFINE_LOG_CATEGORY(LogChocolateFactoryGameInstanceModule);

UChocolateFactoryGameInstanceModule::UChocolateFactoryGameInstanceModule()
{
	UE_LOGFMT(LogChocolateFactoryGameInstanceModule, Display, "UChocolateFactoryGameInstanceModule::UChocolateFactoryGameInstanceModule()");
}

void UChocolateFactoryGameInstanceModule::DispatchLifecycleEvent(ELifecyclePhase phase) {
	Super::DispatchLifecycleEvent(phase);

	if (phase == ELifecyclePhase::CONSTRUCTION) {
		UE_LOGFMT(LogChocolateFactoryGameInstanceModule, Display, "UChocolateFactoryGameInstanceModule::DispatchLifecycleEvent() - CONSTRUCTION");

		ApplySkinOverrides();
	}

	if (phase == ELifecyclePhase::CONSTRUCTION && !WITH_EDITOR) {
		SUBSCRIBE_UOBJECT_METHOD(AFGBuildablePipelineFlowIndicator, UpdateVisuals, [this](TCallScope<void(*)(AFGBuildablePipelineFlowIndicator*, float)>& func, AFGBuildablePipelineFlowIndicator* pipelineFlowIndicator, float dt) {
			if (IsValid(this))
				PipelineFlowIndicatorUpdateVisualsHook(func, pipelineFlowIndicator, dt);
		});
	}
}

void UChocolateFactoryGameInstanceModule::ApplySkinOverrides()
{
	buildableCDOs.Empty();

	for (TPair<TSubclassOf<AFGBuildable>, TSubclassOf<UFGFactorySkinActorData>> skinOverride : SkinOverrides) {
		if (IsValid(skinOverride.Key) && IsValid(skinOverride.Value)) {
			UE_LOGFMT(LogChocolateFactoryGameInstanceModule, Display, "UChocolateFactoryGameInstanceModule::ApplySkinOverrides() - Registering skin override for {0} to {1}", *skinOverride.Key->GetName(), *skinOverride.Value->GetName());

			AFGBuildable* buildableCDO = skinOverride.Key->GetDefaultObject<AFGBuildable>();
			buildableCDOs.Add(buildableCDO);

			buildableCDO->SetmFactorySkinClass(skinOverride.Value);

			if (UBlueprintGeneratedClass* blueprintClass = Cast<UBlueprintGeneratedClass>(skinOverride.Key))
				blueprintClass->UpdateCustomPropertyListForPostConstruction();
		}
	}
}

void UChocolateFactoryGameInstanceModule::PipelineFlowIndicatorUpdateVisualsHook(TCallScope<void(*)(AFGBuildablePipelineFlowIndicator*, float)>& func, AFGBuildablePipelineFlowIndicator* pipelineFlowIndicator, float dt)
{
	if (!IsValid(pipelineFlowIndicator)) {
		return;
	}

	TSubclassOf<UFGItemDescriptor> fluidDescriptor = pipelineFlowIndicator->GetmFluidDescriptor();
	if (PipelineIndicatorDescriptorOverrides.Contains(fluidDescriptor)) {
		pipelineFlowIndicator->SetmFluidDescriptor(PipelineIndicatorDescriptorOverrides[fluidDescriptor]);
	}
}
