#include "ChocolateSinkSubsystem.h"

#include "ChocolateUtils.h"
#include "Engine/Engine.h"
#include "Subsystem/SubsystemActorManager.h"
#include "Logging/StructuredLog.h"

DEFINE_LOG_CATEGORY(LogChocolateSinkSubsystem);

AChocolateSinkSubsystem::AChocolateSinkSubsystem() : Super() {
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
	PrimaryActorTick.TickInterval = 0.1f;

	ReplicationPolicy = ESubsystemReplicationPolicy::SpawnOnServer_Replicate;
}

AChocolateSinkSubsystem* AChocolateSinkSubsystem::Get(UWorld* world) {
	return UChocolateUtils::GetSubsystemActorIncludingParentClasses<AChocolateSinkSubsystem>(world);
}

AChocolateSinkSubsystem* AChocolateSinkSubsystem::Get(UObject* worldContext) {
	UWorld* world = GEngine->GetWorldFromContextObject(worldContext, EGetWorldErrorMode::Assert);

	return Get(world);
}

void AChocolateSinkSubsystem::BeginPlay() {
	UE_LOGFMT(LogChocolateSinkSubsystem, Display, "AChocolateSinkSubsystem::BeginPlay()");
	Super::BeginPlay();
	}

void AChocolateSinkSubsystem::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

void AChocolateSinkSubsystem::FactoryCollectInput(AFGBuildableResourceSink* sink)
{
	UE_LOGFMT(LogChocolateSinkSubsystem, Display, "AChocolateSinkSubsystem::FactoryCollectInput({0})", sink ? *sink->GetName() : TEXT("nullptr"));

	if (!IsValid(sink))
		return;

	// peek only, leave actual collection to the original implementation
	TObjectPtr<UFGFactoryConnectionComponent> input = sink->GetFactoryInputConnections()[0];

	if (!IsValid(input))
		return;

	TArray<FInventoryItem> items;
	if (!input->Factory_PeekOutput(items) || items.Num() == 0)
		return;

	UE_LOGFMT(LogChocolateSinkSubsystem, Display, "AChocolateSinkSubsystem::FactoryCollectInput({0}) peeked {1} items", *sink->GetName(), items.Num());

	size_t itemIndex = 0;
	while (itemIndex < items.Num())
	{
		const TSubclassOf<UFGItemDescriptor> itemClass = items[itemIndex].GetItemClass();
		if (!IsValid(itemClass))
			continue;

		UE_LOGFMT(LogChocolateSinkSubsystem, Display, "AChocolateSinkSubsystem::FactoryCollectInput({0}) peeked item {1}", *sink->GetName(), UFGItemDescriptor::GetName(itemClass));

		int& currentTrainPartIndex = NextTrainPartIndex.FindOrAdd(TWeakObjectPtr<AFGBuildableResourceSink>(sink), 0);;

		if (itemClass == OrderedTrainParts[currentTrainPartIndex])
		{
			currentTrainPartIndex++;

			if (currentTrainPartIndex >= OrderedTrainParts.Num())
			{
				// completed the train
				UE_LOGFMT(LogChocolateSinkSubsystem, Display, "AChocolateSinkSubsystem::FactoryCollectInput({0}) YAY completed the train", *sink->GetName());
				currentTrainPartIndex = 0;
				TotalGoldenTickets++;
			}
		}
		else
		{
			// failed to sink in order
			UE_LOGFMT(LogChocolateSinkSubsystem, Warning, "AChocolateSinkSubsystem::FactoryCollectInput({0}) failed to sink item {1} in order", *sink->GetName(), UFGItemDescriptor::GetName(itemClass));
			
			currentTrainPartIndex = 0;
		}

		itemIndex++;
	}
}
