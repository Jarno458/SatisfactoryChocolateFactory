#include "Module/ChocolateFactoryGameInstanceModule.h"
#include "Logging/StructuredLog.h"


DEFINE_LOG_CATEGORY(LogChocolateFactoryGameInstanceModule);

UChocolateFactoryGameInstanceModule::UChocolateFactoryGameInstanceModule()
{
	UE_LOGFMT(LogChocolateFactoryGameInstanceModule, Display, "UChocolateFactoryGameInstanceModule::UChocolateFactoryGameInstanceModule()");
}

void UChocolateFactoryGameInstanceModule::DispatchLifecycleEvent(ELifecyclePhase phase) {
	Super::DispatchLifecycleEvent(phase);

	if (phase == ELifecyclePhase::CONSTRUCTION && !WITH_EDITOR) {
		SUBSCRIBE_UOBJECT_METHOD(AFGBuildablePipelineFlowIndicator, UpdateVisuals, [this](TCallScope<void(*)(AFGBuildablePipelineFlowIndicator*, float)>& func, AFGBuildablePipelineFlowIndicator* pipelineFlowIndicator, float dt) {
			if (IsValid(this))
				PipelineFlowIndicatorUpdateVisualsHook(func, pipelineFlowIndicator, dt);
		});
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
