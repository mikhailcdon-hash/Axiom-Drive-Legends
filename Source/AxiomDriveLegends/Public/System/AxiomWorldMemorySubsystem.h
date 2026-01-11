#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "System/AxiomPoliceSubsystem.h"
#include "AxiomWorldMemorySubsystem.generated.h"

/**
 * Manages persistent world state, including building damage and NPC memories.
 */
UCLASS()
class AXIOMDRIVELEGENDS_API UAxiomWorldMemorySubsystem
    : public UWorldSubsystem {
  GENERATED_BODY()

public:
  /** Registers a building's current state */
  void RegisterBuildingDamage(FString BuildingID, float CurrentHealth);

  /** Retrieves a building's saved health */
  float GetSavedBuildingHealth(FString BuildingID) const;

  /** Records a crime in a district to influence future police presence */
  void RegisterCrimeInDistrict(FName DistrictID, ECrimeSeverity Severity);

  /** Returns numerical crime level (0.0 to 1.0) */
  float GetDistrictCrimeLevel(FName DistrictID) const;

  /** Marks an area with a specific reputation trait */
  void SetAreaReputation(FName DistrictID, FString Trait, float Value);

protected:
  UPROPERTY()
  TMap<FString, float> BuildingHealthMap;

  UPROPERTY()
  TMap<FName, float> AreaHeatLevels;

  UPROPERTY()
  TMap<FName, float> DistrictCrimeHistory;
};
