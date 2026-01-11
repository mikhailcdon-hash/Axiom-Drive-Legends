#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "AxiomSimulationSubsystem.generated.h"

/**
 * Subsystem for managing global world simulation, including time skips and NPC
 * persistence.
 */
UCLASS()
class AXIOMDRIVELEGENDS_API UAxiomSimulationSubsystem : public UWorldSubsystem {
  GENERATED_BODY()

public:
  /** Simulates world changes over a specified duration (e.g., during jail time)
   */
  UFUNCTION(BlueprintCallable, Category = "Simulation")
  void SimulateTimeSkip(float DeltaHours);

private:
  void UpdateNPCRoutines();
  void RandomizeDistrictStates();
};
