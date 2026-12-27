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
	PrimaryComponentTick.TickInterval = 0.0f;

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
	FG_DOREPCONDITIONAL_WITH_NOTIFY(UChocolateResourceSinkComponent, trainCompleted, OnRep_TrainCompleted);
}

void UChocolateResourceSinkComponent::BeginPlay()
{
	Super::BeginPlay();

	if (GetOwner()->HasAuthority())
		SetReplicationRelevancyOwner(GetOwner());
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

	int oldValue = nextTrainPartIndex;

	for (const FInventoryItem& item : items)
	{
		const TSubclassOf<UFGItemDescriptor> itemClass = item.GetItemClass();
		if (!IsValid(itemClass))
			continue;

		if (itemClass == OrderedTrainParts[nextTrainPartIndex])
		{
			nextTrainPartIndex++;

			if (nextTrainPartIndex >= OrderedTrainParts.Num())
			{
				// completed the train
				nextTrainPartIndex = 0;
				trainCompleted = TrainResult::Success;
				mPropertyReplicator.MarkPropertyDirty(GET_MEMBER_NAME_CHECKED(UChocolateResourceSinkComponent, trainCompleted));
				OnRep_TrainCompleted();
				
				AChocolateSinkSubsystem* ChocolateSinkSubsystem = AChocolateSinkSubsystem::Get(GetWorld());
				if (IsValid(ChocolateSinkSubsystem))
					ChocolateSinkSubsystem->CompleteTrainSink();
			}
		}
		else
		{
			// failed to sink in order
			nextTrainPartIndex = 0;
			trainCompleted = TrainResult::Failure;
			mPropertyReplicator.MarkPropertyDirty(GET_MEMBER_NAME_CHECKED(UChocolateResourceSinkComponent, trainCompleted));
			OnRep_TrainCompleted();
		}
	}

	if (oldValue != nextTrainPartIndex)
		mPropertyReplicator.MarkPropertyDirty(GET_MEMBER_NAME_CHECKED(UChocolateResourceSinkComponent, nextTrainPartIndex));
}

void UChocolateResourceSinkComponent::OnRep_TrainCompleted() const
{
	if (trainCompleted == TrainResult::Success)
		OnTrainSinkCycleReset.Broadcast(true);
	else if (trainCompleted == TrainResult::Failure)
		OnTrainSinkCycleReset.Broadcast(false); 
}
