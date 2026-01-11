#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "AxiomWorldEventSubsystem.generated.h"

USTRUCT(BlueprintType)
struct FWorldEventData {
  GENERATED_BODY()

  UPROPERTY(EditAnywhere)
  FString EventName;

  UPROPERTY(EditAnywhere)
  FVector Location;

  UPROPERTY(EditAnywhere)
  float Duration;

  UPROPERTY(EditAnywhere)
  bool bRequiresCleanup = true;
};

/**
 * Orchestrates autonomous world events like protests and parades.
 */
UCLASS()
class AXIOMDRIVELEGENDS_API UAxiomWorldEventSubsystem : public UWorldSubsystem {
  GENERATED_BODY()

public:
  /** Triggers a predefined world event */
  void TriggerEvent(FWorldEventData Event);

  /** Logic loop for random world accidents */
  void SimulateAmbientEvents();

protected:
  TArray<FWorldEventData> ActiveEvents;
};
