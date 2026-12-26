#pragma once

#include "CoreMinimal.h"
#include "FGInventoryComponent.h"
#include "FGResourceSinkSubsystem.h"
#include "Subsystem/ModSubsystem.h"

#include "Resources/FGItemDescriptor.h"

#include "ChocolateSinkSubsystem.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(LogChocolateSinkSubsystem, Log, All);

constexpr int64 TRAIN_POINTS_VALUE = 10000;

USTRUCT(BlueprintType)
struct FChocolateReplicatedSinkPoints
{
	GENERATED_BODY()

public:
	UPROPERTY(SaveGame, BlueprintReadOnly)
	int64 PointsUntilNextGoldenTicket;

	UPROPERTY(SaveGame, BlueprintReadOnly)
	int64 TotalPointsForGoldenTicket;

	UPROPERTY(SaveGame, BlueprintReadOnly)
	int TotalGoldenTickets;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPointsChanged, const FChocolateReplicatedSinkPoints&, SinkPoints);

UCLASS()
class AChocolateSinkSubsystem : public AModSubsystem, public IFGSaveInterface
{
	GENERATED_BODY()

public:
	AChocolateSinkSubsystem();

	static AChocolateSinkSubsystem* Get(const UWorld* world);
	UFUNCTION(BlueprintPure, Category = "Schematic", DisplayName = "Get Chocolate Sink Subsystem", Meta = (DefaultToSelf = "worldContext"))
	static AChocolateSinkSubsystem* Get(const UObject* worldContext);

protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	// Begin IFGSaveInterface
	virtual void PreSaveGame_Implementation(int32 saveVersion, int32 gameVersion) override {};
	virtual void PostSaveGame_Implementation(int32 saveVersion, int32 gameVersion) override {};
	virtual void PreLoadGame_Implementation(int32 saveVersion, int32 gameVersion) override {};
	virtual void PostLoadGame_Implementation(int32 saveVersion, int32 gameVersion) override {};
	virtual void GatherDependencies_Implementation(TArray<UObject*>& out_dependentObjects) override {};
	virtual bool NeedTransform_Implementation() override { return false; };
	virtual bool ShouldSave_Implementation() const override { return true; };
	// End IFSaveInterface

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UFGItemDescriptor> GoldenCouponClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UFGItemDescriptor> CoalClass;

private:
	bool isInitialized = false;

	FCriticalSection SinkMutex;

	bool sinkPointsUpdated = false;

	UPROPERTY(SaveGame, Replicated)
	TArray<float> graphPointHistory;

	std::atomic_int64_t accumulatedPointsPastInterval;

public:
	UPROPERTY(SaveGame, BlueprintReadOnly, ReplicatedUsing = OnNewPointsReplicated)
	FChocolateReplicatedSinkPoints SinkPoints;

	UFUNCTION(BlueprintPure)
	TSubclassOf<UFGItemDescriptor> GetGoldenCouponClass() const { return GoldenCouponClass; }

	void CalculateAccumulatedPointsPastInterval();

	UFUNCTION(BlueprintCallable)
	TArray<float> GetGraphPointHistory() const { return graphPointHistory; }
	
	void CompleteTrainSink();

	FInventoryStack ClaimGoldenTickets();
	void ReturnTickets(int NumberOfGoldenTickets);

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnPointsChanged OnPointsChanged;

private:
	void InitializeFromTick(const AFGResourceSinkSubsystem* resourceSinkSubsystem);

public:
	UFUNCTION() // For event hookup
	void OnNewPointsReplicated() const;
};
