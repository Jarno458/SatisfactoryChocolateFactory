#include "ChocolateSinkSubsystem.h"

#include "ChocolateUtils.h"
#include "Engine/Engine.h"
#include "Subsystem/SubsystemActorManager.h"
#include "Logging/StructuredLog.h"
#include "Net/UnrealNetwork.h"

DEFINE_LOG_CATEGORY(LogChocolateSinkSubsystem);

AChocolateSinkSubsystem::AChocolateSinkSubsystem() : Super() {
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
	PrimaryActorTick.TickInterval = 0.1f;

	ReplicationPolicy = ESubsystemReplicationPolicy::SpawnOnServer_Replicate;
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

	DOREPLIFETIME(AChocolateSinkSubsystem, totalGoldenTickets);
}

void AChocolateSinkSubsystem::BeginPlay() {
	UE_LOGFMT(LogChocolateSinkSubsystem, Display, "AChocolateSinkSubsystem::BeginPlay()");
	Super::BeginPlay();
	}

void AChocolateSinkSubsystem::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

void AChocolateSinkSubsystem::RewardGoldenTickets(int count)
{
	FPlatformAtomics::InterlockedAdd(&totalGoldenTickets, count);

	 //read in cpp with FPlatformAtomics::AtomicRead(&totalGoldenTickets);
}
