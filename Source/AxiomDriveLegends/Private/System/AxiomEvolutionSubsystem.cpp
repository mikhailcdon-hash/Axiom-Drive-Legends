#include "System/AxiomEvolutionSubsystem.h"
#include "System/AxiomNewsSubsystem.h"

void UAxiomEvolutionSubsystem::SetSeason(EWorldSeason NewSeason) {
  CurrentSeason = NewSeason;
  UE_LOG(LogTemp, Warning,
         TEXT("Evolution: Season changed to %d. (Swapping materials, adjusting "
              "foliage)"),
         (uint8)NewSeason);
}

void UAxiomEvolutionSubsystem::AdvanceConstruction(float DaysPassed) {
  UE_LOG(
      LogTemp, Log,
      TEXT("Evolution: Long-term construction projects advanced by %f days."),
      DaysPassed);
}

void UAxiomEvolutionSubsystem::UpdateCityPhases() {
  // Shifting district dynamics based on reputation and crime
  UE_LOG(LogTemp, Log,
         TEXT("Evolution: Analyzing city trends and shaping future zones."));
}
