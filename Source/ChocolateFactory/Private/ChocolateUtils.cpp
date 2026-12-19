#include "ChocolateUtils.h"

#include "Logging/StructuredLog.h"
#include "Engine/BlueprintGeneratedClass.h"
#include "Engine/Texture2D.h"

DEFINE_LOG_CATEGORY(LogChocolateUtils)

UTexture2D* UChocolateUtils::GetCostIconForSchematic(TSubclassOf<UFGSchematic> schematic)
{
	TArray<FItemAmount> costs = UFGSchematic::GetCost(schematic);

	UTexture2D* icon = nullptr;

	if (costs.Num() > 0)
	{
		TSubclassOf<UFGItemDescriptor> itemDescriptor = costs[0].ItemClass;
		if (IsValid(itemDescriptor))
		{
			icon = UFGItemDescriptor::GetSmallIcon(itemDescriptor);

			if (IsValid(icon))
				return icon;

			icon = UFGItemDescriptor::GetBigIcon(itemDescriptor);
		}
	}

	return icon;
};