#include "ChocolateSinkSubsystem.h"

#include "ChocolateUtils.h"
#include "Engine/Engine.h"
#include "Subsystem/SubsystemActorManager.h"
#include "Logging/StructuredLog.h"
#include "Net/UnrealNetwork.h"
#include "Net/Core/PushModel/PushModel.h"

DEFINE_LOG_CATEGORY(LogChocolateSinkSubsystem);

AChocolateSinkSubsystem::AChocolateSinkSubsystem() : Super() {
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
	PrimaryActorTick.TickInterval = 0.1f;

	ReplicationPolicy = ESubsystemReplicationPolicy::SpawnOnServer_Replicate;

	// initial values, will be overridden by loaded Save data
	SinkPoints.TotalGoldenTickets = 0;
	SinkPoints.TotalPointsForGoldenTicket = TRAIN_POINTS_VALUE * 2;
	SinkPoints.PointsUntilNextGoldenTicket = SinkPoints.TotalPointsForGoldenTicket;
}

AChocolateSinkSubsystem* AChocolateSinkSubsystem::Get(const UWorld* world) {
	return UChocolateUtils::GetSubsystemActorIncludingParentClasses<AChocolateSinkSubsystem>(world);
}

AChocolateSinkSubsystem* AChocolateSinkSubsystem::Get(const UObject* worldContext) {
	UWorld* world = GEngine->GetWorldFromContextObject(worldContext, EGetWorldErrorMode::Assert);

	return Get(world);
}

void AChocolateSinkSubsystem::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	FDoRepLifetimeParams replicationParams;
	replicationParams.bIsPushBased = true;
	DOREPLIFETIME_WITH_PARAMS_FAST(AChocolateSinkSubsystem, SinkPoints, replicationParams);
	DOREPLIFETIME_WITH_PARAMS_FAST(AChocolateSinkSubsystem, graphPointHistory, replicationParams);
}

void AChocolateSinkSubsystem::BeginPlay() {
	UE_LOGFMT(LogChocolateSinkSubsystem, Display, "AChocolateSinkSubsystem::BeginPlay()");
	Super::BeginPlay();
}

void AChocolateSinkSubsystem::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (!HasAuthority())
		return;

	if (!isInitialized)
	{
		AFGResourceSinkSubsystem* resourceSinkSubsystem = AFGResourceSinkSubsystem::Get(GetWorld());
		if (!IsValid(resourceSinkSubsystem))
			return;

		InitializeFromTick(resourceSinkSubsystem);
		isInitialized = true;
	}

	if (sinkPointsUpdated)
	{
		sinkPointsUpdated = false;

		OnNewPointsReplicated();
	}
}

void AChocolateSinkSubsystem::InitializeFromTick(const AFGResourceSinkSubsystem* resourceSinkSubsystem)
{
	//if it didn't get set based on save game we will prefill it
	if (graphPointHistory.IsEmpty()) {
		graphPointHistory.SetNum(resourceSinkSubsystem->mGlobalHistorySize); //should be 10
		for (int i = 0; i < graphPointHistory.Num(); i++) {
			graphPointHistory[i] = 0;
		}
	}
}

void AChocolateSinkSubsystem::CalculateAccumulatedPointsPastInterval()
{
	int64 accumulatedPoints = accumulatedPointsPastInterval.exchange(0, std::memory_order_acq_rel);

	if (!graphPointHistory.IsEmpty())
		graphPointHistory.RemoveAt(0);
	graphPointHistory.Add(accumulatedPoints);

	MARK_PROPERTY_DIRTY_FROM_NAME(AChocolateSinkSubsystem, graphPointHistory, this);
}

void AChocolateSinkSubsystem::CompleteTrainSink()
{
	if (!HasAuthority())
	{
		UE_LOGFMT(LogChocolateSinkSubsystem, Error, "AChocolateSinkSubsystem::CompleteTrainSink() - Only the server can complete the train sink!");
		return;
	}

	FScopeLock Lock(&SinkMutex);
	{
		SinkPoints.PointsUntilNextGoldenTicket -= TRAIN_POINTS_VALUE;

		accumulatedPointsPastInterval.fetch_add(TRAIN_POINTS_VALUE, std::memory_order_relaxed);

		int64 newValue = SinkPoints.PointsUntilNextGoldenTicket;

		if (newValue <= 0)
		{
			SinkPoints.TotalGoldenTickets++;

			SinkPoints.TotalPointsForGoldenTicket *= 1.1f;

			SinkPoints.PointsUntilNextGoldenTicket += (-newValue) + SinkPoints.TotalPointsForGoldenTicket;
		}
	}

	MARK_PROPERTY_DIRTY_FROM_NAME(AChocolateSinkSubsystem, SinkPoints, this);

	sinkPointsUpdated = true;
}

FInventoryStack AChocolateSinkSubsystem::ClaimGoldenTickets()
{
	FInventoryStack goldenTickets;

	FScopeLock Lock(&SinkMutex);
	{
		int obtainable = FMath::Min(SinkPoints.TotalGoldenTickets, UFGItemDescriptor::GetStackSize(GoldenCouponClass));

		goldenTickets = FInventoryStack(obtainable, GoldenCouponClass);

		SinkPoints.TotalGoldenTickets -= obtainable;
	}

	MARK_PROPERTY_DIRTY_FROM_NAME(AChocolateSinkSubsystem, SinkPoints, this);

	sinkPointsUpdated = true;

	return goldenTickets;
}

void AChocolateSinkSubsystem::ReturnTickets(int NumberOfGoldenTickets)
{
	FScopeLock Lock(&SinkMutex);
	{
		SinkPoints.TotalGoldenTickets += NumberOfGoldenTickets;
	}

	MARK_PROPERTY_DIRTY_FROM_NAME(AChocolateSinkSubsystem, SinkPoints, this);

	sinkPointsUpdated = true;
}

void AChocolateSinkSubsystem::OnNewPointsReplicated() const
{
	OnPointsChanged.Broadcast(SinkPoints);
}
