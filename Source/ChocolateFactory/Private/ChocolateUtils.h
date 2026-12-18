#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Subsystem/SubsystemActorManager.h"
#include "ChocolateUtils.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(LogChocolateUtils, Log, All);

UCLASS()
class UChocolateUtils : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Skins")
	static void RefreshClassDefaults(UClass* Class);

	template<typename T>
	static T* GetSubsystemActorIncludingParentClasses(UWorld* world) {
		USubsystemActorManager* SubsystemActorManager = world->GetSubsystem<USubsystemActorManager>();
		fgcheck(SubsystemActorManager);

		for (const TPair<TSubclassOf<AModSubsystem>, TObjectPtr<AModSubsystem>>& subsystemEntry : SubsystemActorManager->GetSubsystemActors()) {
			if (subsystemEntry.Key->IsChildOf(T::StaticClass()))
				return Cast<T>(subsystemEntry.Value);
		}

		return nullptr;
	}
};
