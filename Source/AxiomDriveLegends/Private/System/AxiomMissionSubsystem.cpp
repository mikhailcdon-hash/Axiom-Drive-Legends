#include "System/AxiomMissionSubsystem.h"

void UAxiomMissionSubsystem::StartRaceCreation(FName RaceID) {
  CurrentEditingRace = FCustomRaceData();
  CurrentEditingRace.RaceID = RaceID;
  UE_LOG(LogTemp, Warning, TEXT("Mission: Started creating race %s"),
         *RaceID.ToString());
}

void UAxiomMissionSubsystem::AddCheckpoint(FVector Location) {
  FCheckpointData NewCP;
  NewCP.Location = Location;
  NewCP.Order = CurrentEditingRace.Checkpoints.Num();
  CurrentEditingRace.Checkpoints.Add(NewCP);
  UE_LOG(LogTemp, Log, TEXT("Mission: Checkpoint %d added at %s"), NewCP.Order,
         *Location.ToString());
}

bool UAxiomMissionSubsystem::SaveRace() {
  if (CurrentEditingRace.Checkpoints.Num() < 2)
    return false;

  SavedRaces.Add(CurrentEditingRace.RaceID, CurrentEditingRace);
  UE_LOG(LogTemp, Warning, TEXT("Mission: Race %s saved with %d checkpoints."),
         *CurrentEditingRace.RaceID.ToString(),
         CurrentEditingRace.Checkpoints.Num());
  return true;
}

bool UAxiomMissionSubsystem::PlayRace(FName RaceID) {
  if (!SavedRaces.Contains(RaceID))
    return false;

  UE_LOG(LogTemp, Log, TEXT("Mission: Starting custom race %s! GO!"),
         *RaceID.ToString());
  // Logic: Spawn visual checkpoints and start timer
  return true;
}
