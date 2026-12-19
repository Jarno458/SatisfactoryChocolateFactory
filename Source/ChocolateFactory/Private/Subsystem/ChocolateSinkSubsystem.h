#pragma once

#include "CoreMinimal.h"
#include "Subsystem/ModSubsystem.h"

#include "Resources/FGItemDescriptor.h"

#include "ChocolateSinkSubsystem.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(LogChocolateSinkSubsystem, Log, All);

UCLASS()
class AChocolateSinkSubsystem : public AModSubsystem
{
	GENERATED_BODY()

public:
	AChocolateSinkSubsystem();

	static AChocolateSinkSubsystem* Get(UWorld* world);
	UFUNCTION(BlueprintPure, Category = "Schematic", DisplayName = "Get Chocolate Sink Subsystem", Meta = (DefaultToSelf = "worldContext"))
	static AChocolateSinkSubsystem* Get(UObject* worldContext);



protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UFGItemDescriptor> goldenCouponClass;

private:

public:
	UFUNCTION(BlueprintPure)
	TSubclassOf<UFGItemDescriptor> GetGoldenCouponClass() const { return goldenCouponClass; };

private:

};
