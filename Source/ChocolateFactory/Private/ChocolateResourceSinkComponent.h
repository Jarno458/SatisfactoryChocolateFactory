#pragma once

#include "CoreMinimal.h"
#include "Buildables/FGBuildableResourceSink.h"
#include "Components/ActorComponent.h"
#include "Resources/FGItemDescriptor.h"

#include "ChocolateResourceSinkComponent.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(LogChocolateResourceSinkComponent, Log, All);

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class UChocolateResourceSinkComponent : public UActorComponent, public IFGSaveInterface
{
	GENERATED_BODY()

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
	UChocolateResourceSinkComponent();

	UFUNCTION(BlueprintPure, DisplayName = "Get Additional Depots Per Player Data")
	static UChocolateResourceSinkComponent* Get(const AFGBuildableResourceSink* sink);

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TArray<TSubclassOf<UFGItemDescriptor>> OrderedTrainParts;

private:
	UPROPERTY(SaveGame, Replicated)
	int8 nextTrainPartIndex = 0;

	UPROPERTY(SaveGame)
	int pendingTicketsToAward = 0;

public:
	UFUNCTION(BlueprintPure, Category="ChocolateResourceSink")
	int GetNextTrainPartIndex() const { return nextTrainPartIndex; }

	UFUNCTION(BlueprintCallable, Category = "ChocolateResourceSink")
	TArray<TSubclassOf<UFGItemDescriptor>> GetOrderedTrainParts() const { return OrderedTrainParts; }

	void FactoryCollectInput();
};

