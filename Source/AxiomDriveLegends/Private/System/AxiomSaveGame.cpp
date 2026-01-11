#include "System/AxiomSaveGame.h"

UAxiomSaveGame::UAxiomSaveGame() {
  BodyDNAString = "";
  SavedFunds = 1000.0f; // Starting cash
  LastKnownLocation = FVector::ZeroVector;
  EventHistory.Empty();
  PersistentBuildings.Empty();
  DistrictHeat.Empty();
}
