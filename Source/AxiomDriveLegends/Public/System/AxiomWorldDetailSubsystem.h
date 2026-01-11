#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "AxiomWorldDetailSubsystem.generated.h"

/**
 * Manages small environmental details: crime scenes, persistent wrecks, and
 * lore notes.
 */
UCLASS()
class AXIOMDRIVELEGENDS_API UAxiomWorldDetailSubsystem
    : public UWorldSubsystem {
  GENERATED_BODY()

public:
  /** Records a crime scene that stays in the world */
  void SpawnCrimeScene(FVector Location, FString CrimeType);

  /** Logic to clean up old crime scenes over time */
  void CleanupOldScenes();

  /** Spawns a persistent wreckage actor */
  void RegisterVehicleWreck(FVector Location, FString VehicleID);
};
