#include "System/AxiomWorldDetailSubsystem.h"

void UAxiomWorldDetailSubsystem::SpawnCrimeScene(FVector Location,
                                                 FString CrimeType) {
  UE_LOG(LogTemp, Warning,
         TEXT("WorldDetail: Investigation ongoing at %s for %s. (Tape, Vans, "
              "NPC Investigators)"),
         *Location.ToString(), *CrimeType);
}

void UAxiomWorldDetailSubsystem::CleanupOldScenes() {
  UE_LOG(LogTemp, Log,
         TEXT("WorldDetail: Cleaning up old crime scenes and wreckage."));
}

void UAxiomWorldDetailSubsystem::RegisterVehicleWreck(FVector Location,
                                                      FString VehicleID) {
  UE_LOG(LogTemp, Warning,
         TEXT("WorldDetail: Persistent wreck of %s registered at %s."),
         *VehicleID, *Location.ToString());
}
