#include "ChocolateUtils.h"

#include "Components/PanelWidget.h"
#include "Logging/StructuredLog.h"
#include "Engine/BlueprintGeneratedClass.h"
#include "Engine/Texture2D.h"
#include "Blueprint/WidgetTree.h" // <-- Add this include to resolve UWidgetTree* incomplete type

DEFINE_LOG_CATEGORY(LogChocolateUtils)

UTexture2D* UChocolateUtils::GetCostIconForSchematic(TSubclassOf<UFGSchematic> schematic) {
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
}

UWidget* UChocolateUtils::GetActualFirstChildWidgetOfClass(UWidget* rootWidget, TSubclassOf<UWidget> widgetClass) {
	UPanelWidget* panelWidget = Cast<UPanelWidget>(rootWidget);
	if (!IsValid(panelWidget))
		return nullptr;

	for (UWidget* childWidget : panelWidget->GetAllChildren())
	{
		if (childWidget->IsA(widgetClass))
			return childWidget;
	}

	return nullptr;
};

