#include "ChocolateResourceSinkComponent.h"

#include "FGFactoryConnectionComponent.h"
#include "Buildables/FGBuildableResourceSink.h"
#include "Logging/StructuredLog.h"
#include "Net/UnrealNetwork.h"
#include "Subsystem/ChocolateSinkSubsystem.h"

DEFINE_LOG_CATEGORY(LogChocolateResourceSinkComponent);

UChocolateResourceSinkComponent::UChocolateResourceSinkComponent() {
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = true;
	PrimaryComponentTick.TickInterval = 0.1f;

	SetIsReplicatedByDefault(true);
}

UChocolateResourceSinkComponent* UChocolateResourceSinkComponent::Get(const AFGBuildableResourceSink* sink)
{
	if (!IsValid(sink))
	{
		UE_LOGFMT(LogChocolateResourceSinkComponent, Error, "UChocolateResourceSinkComponent::Get() - Invalid sink!");
		return nullptr;
	}

	return sink->FindComponentByClass<UChocolateResourceSinkComponent>();
}

void UChocolateResourceSinkComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	FDoRepLifetimeParams replicationParams;
	replicationParams.bIsPushBased = true;
	DOREPLIFETIME_WITH_PARAMS_FAST(UChocolateResourceSinkComponent, mPropertyReplicator, replicationParams);
}

void UChocolateResourceSinkComponent::GetConditionalReplicatedProps(TArray<FFGCondReplicatedProperty>& outProps) const
{
	FG_DOREPCONDITIONAL(UChocolateResourceSinkComponent, nextTrainPartIndex);
}

bool UChocolateResourceSinkComponent::IsPropertyRelevantForConnection(UNetConnection* netConnection, const FProperty* property) const
{
	return mReplicationRelevancyOwner && mReplicationRelevancyOwner->IsPropertyRelevantForConnection(netConnection, property);
}

void UChocolateResourceSinkComponent::SetReplicationRelevancyOwner(UObject* relevancyOwner)
{
	if (!relevancyOwner->Implements<UFGConditionalReplicationInterface>()){
		UE_LOGFMT(LogChocolateResourceSinkComponent, Error, "UChocolateResourceSinkComponent::SetReplicationRelevancyOwner() - Invalid relevancy owner!");
		return;
	}
	
	mReplicationRelevancyOwner.SetObject(relevancyOwner);
	mReplicationRelevancyOwner.SetInterface(Cast<IFGConditionalReplicationInterface>(relevancyOwner));
	mReplicationRelevancyOwner->OnInvalidateRelevantPropertiesCache().AddUObject(this, &UChocolateResourceSinkComponent::OnRelevancyOwnerInvalidatedRelevantPropertiesCache);
}

void UChocolateResourceSinkComponent::OnRelevancyOwnerInvalidatedRelevantPropertiesCache() const
{
	mPropertyReplicator.InvalidateRelevantPropertiesCache();
}

void UChocolateResourceSinkComponent::FactoryCollectInput() {
	AActor* actor = GetOwner();

	if (!IsValid(actor) || !actor->HasAuthority())
		return;

	const AFGBuildableResourceSink* sink = Cast<AFGBuildableResourceSink>(actor);

	if (!IsValid(sink))
		return;

	// peek only, leave actual collection to the original implementation
	TObjectPtr<UFGFactoryConnectionComponent> input = sink->GetmFactoryInputConnections()[0];

	if (!IsValid(input))
		return;

	TArray<FInventoryItem> items;
	if (!input->Factory_PeekOutput(items) || items.Num() == 0)
		return;

	size_t itemIndex = 0;
	while (itemIndex < items.Num())
	{
		const TSubclassOf<UFGItemDescriptor> itemClass = items[itemIndex].GetItemClass();
		if (!IsValid(itemClass))
			continue;

		if (itemClass == OrderedTrainParts[nextTrainPartIndex])
		{
			nextTrainPartIndex++;

			if (nextTrainPartIndex >= OrderedTrainParts.Num())
			{
				// completed the train
				nextTrainPartIndex = 0;
				
				AChocolateSinkSubsystem* ChocolateSinkSubsystem = AChocolateSinkSubsystem::Get(GetWorld());
				if (IsValid(ChocolateSinkSubsystem))
				{
					ChocolateSinkSubsystem->RewardGoldenTickets(1);
				}
			}
		}
		else
		{
			// failed to sink in order
			nextTrainPartIndex = 0;
		}

		itemIndex++;
	}
}
