#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "AxiomEvolutionSubsystem.generated.h"

UENUM(BlueprintType)
enum class EWorldSeason : uint8 { Spring, Summer, Autumn, Winter };

/**
 * Manages long-term world evolution, seasons, and city-shaping projects.
 */
UCLASS()
class AXIOMDRIVELEGENDS_API UAxiomEvolutionSubsystem : public UWorldSubsystem {
  GENERATED_BODY()

public:
  /** Advances the world season and updates visual parameters */
  void SetSeason(EWorldSeason NewSeason);

  /** Progresses construction projects (Buildings being rebuilt) */
  void AdvanceConstruction(float DaysPassed);

  /** Logic loop to check for the city's future shaping based on player
   * reputation */
  void UpdateCityPhases();

protected:
  UPROPERTY()
  EWorldSeason CurrentSeason = EWorldSeason::Summer;
};
