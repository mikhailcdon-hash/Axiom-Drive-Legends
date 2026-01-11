#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "AxiomEconomySubsystem.generated.h"

UENUM(BlueprintType)
enum class EBusinessState : uint8 { Open, Closed, Bankrupt, UnderRepair };

/**
 * Manages the dynamic economy, business states, and supply chains.
 */
UCLASS()
class AXIOMDRIVELEGENDS_API UAxiomEconomySubsystem : public UWorldSubsystem {
  GENERATED_BODY()

public:
  /** Checks if a specific business can operate */
  UFUNCTION(BlueprintPure, Category = "Economy")
  EBusinessState GetBusinessState(FName BusinessID) const;

  /** Forces a business into a state (e.g. Bankrupt due to crime) */
  void SetBusinessState(FName BusinessID, EBusinessState NewState);

  /** Simulates a supply chain delay (increases prices temporarily) */
  void TriggerSupplyShortage(FString ResourceType, float Duration);

protected:
  UPROPERTY()
  TMap<FName, EBusinessState> BusinessStates;

  UPROPERTY()
  TMap<FString, float> ResourcePriceMultipliers;
};
