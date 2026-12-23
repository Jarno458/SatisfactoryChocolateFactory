#include "LightweightLoadFix.h"
#include "Buildables/FGBuildable.h"
#include "FGBlueprintProxy.h"
#include "FGGameState.h"
#include "FGLightweightBuildableSubsystem.h"
#include "Patching/NativeHookManager.h"

void InstallLightweightLoadFix()
{
#if !WITH_EDITOR
	SUBSCRIBE_METHOD(AFGLightweightBuildableSubsystem::AddFromBuildable,
		[](auto& Scope, AFGLightweightBuildableSubsystem* Lightweights, AFGBuildable* Buildable, AActor* BuildEffectInstigator, AFGBlueprintProxy* BlueprintProxy)
	{
		static const FObjectProperty* CachedGameState = FindFProperty<FObjectProperty>(
			AFGLightweightBuildableSubsystem::StaticClass(), TEXT("mCachedGameState"));
		if (!CachedGameState || CachedGameState->GetObjectPropertyValue_InContainer(Lightweights)) return;

		UWorld* World = Lightweights->GetWorld();
		if (AFGGameState* GameState = World ? World->GetGameState<AFGGameState>() : nullptr)
			CachedGameState->SetObjectPropertyValue_InContainer(Lightweights, GameState);
	});
#endif
}
