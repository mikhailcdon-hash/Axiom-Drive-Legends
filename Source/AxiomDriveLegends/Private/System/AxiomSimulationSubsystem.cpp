#include "System/AxiomSimulationSubsystem.h"
#include "System/AxiomWeatherSubsystem.h"

void UAxiomSimulationSubsystem::SimulateTimeSkip(float DeltaHours) {
  UE_LOG(LogTemp, Warning,
         TEXT("Simulation: Processing world state for %.2f hours skip..."),
         DeltaHours);

  // 1. Randomize Weather
  UAxiomWeatherSubsystem *Weather =
      GetWorld()->GetGameInstance()->GetSubsystem<UAxiomWeatherSubsystem>();
  if (Weather) {
    // High chance of weather change after skip
    if (FMath::FRand() < 0.8f) {
      Weather->SetWeather((EWeatherState)FMath::RandRange(0, 4));
    }
  }

  // 2. NPC Persistence: Randomize which NPCs are in 'Working' vs 'Shopping'
  // states
  UpdateNPCRoutines();

  // 3. District States: Randomize activity levels
  RandomizeDistrictStates();

  UE_LOG(LogTemp, Log,
         TEXT("Simulation: Time skip complete. World state updated."));
}

void UAxiomSimulationSubsystem::UpdateNPCRoutines() {
  // Logic: Iterate through all PedestrianRoutineComponents and advance their
  // state
}

void UAxiomSimulationSubsystem::RandomizeDistrictStates() {
  // Logic: Adjust traffic density and crime frequency based on simulated time
}
