#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "PlatformEnforcer.generated.h"

/**
 * Enforces platform restrictions (High-End Only).
 * Strictly forbids Mobile deployment.
 */
UCLASS()
class AXIOMDRIVELEGENDS_API UPlatformEnforcer
    : public UBlueprintFunctionLibrary {
  GENERATED_BODY()

public:
  /** Checks platform and quits if Mobile. Returns true if allowed to run. */
  UFUNCTION(BlueprintCallable, Category = "System")
  static bool CheckPlatform();
};
