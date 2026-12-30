#pragma once

#include "CoreMinimal.h"
#include "FGSchematic.h"
#include "Components/Widget.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Subsystem/SubsystemActorManager.h"
#include "ChocolateUtils.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(LogChocolateUtils, Log, All);

UCLASS()
class UChocolateUtils : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintPure)
	static UTexture2D* GetCostIconForSchematic(TSubclassOf<UFGSchematic> schematic);

	 // SML's USMLBlueprintWidgetLibrary::FindChildWidgetsOfClass thinks is fine to return itzelf if the current widget is of the requested class
	UFUNCTION(BlueprintCallable)
	static UWidget* GetActualFirstChildWidgetOfClass(UWidget* rootWidget, TSubclassOf< UWidget > widgetClass);

	template<typename T>
	static T* GetSubsystemActorIncludingParentClasses(const UWorld* world) {
		USubsystemActorManager* SubsystemActorManager = world->GetSubsystem<USubsystemActorManager>();
		fgcheck(SubsystemActorManager);

		for (const TPair<TSubclassOf<AModSubsystem>, TObjectPtr<AModSubsystem>>& subsystemEntry : SubsystemActorManager->GetSubsystemActors()) {
			if (subsystemEntry.Key->IsChildOf(T::StaticClass()))
				return Cast<T>(subsystemEntry.Value);
		}

		return nullptr;
	}
};
