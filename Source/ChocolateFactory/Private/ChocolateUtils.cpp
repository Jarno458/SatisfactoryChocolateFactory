#include "ChocolateUtils.h"

#include "Logging/StructuredLog.h"
#include "Engine/BlueprintGeneratedClass.h"

DEFINE_LOG_CATEGORY(LogChocolateUtils);

void UChocolateUtils::RefreshClassDefaults(UClass* Class)
{
    if (UBlueprintGeneratedClass* Blueprint = Cast<UBlueprintGeneratedClass>(Class))
        Blueprint->UpdateCustomPropertyListForPostConstruction();
}