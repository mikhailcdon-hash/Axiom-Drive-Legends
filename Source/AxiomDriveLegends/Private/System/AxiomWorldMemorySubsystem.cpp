#include "System/AxiomWorldMemorySubsystem.h"
#include "System/AxiomPoliceSubsystem.h"

void UAxiomWorldMemorySubsystem::RegisterBuildingDamage(FString BuildingID,
                                                        float CurrentHealth) {
  BuildingHealthMap.Add(BuildingID, CurrentHealth);
  UE_LOG(LogTemp, Log, TEXT("WorldMemory: Building %s health updated to %f"),
         *BuildingID, CurrentHealth);
}

float UAxiomWorldMemorySubsystem::GetSavedBuildingHealth(
    FString BuildingID) const {
  if (BuildingHealthMap.Contains(BuildingID)) {
    return BuildingHealthMap[BuildingID];
  }
  return 100.0f; // Default full health
}

void UAxiomWorldMemorySubsystem::RegisterCrimeInDistrict(
    FName DistrictID, ECrimeSeverity Severity) {
  float Delta = 0.05f; // Minor
  if (Severity == ECrimeSeverity::Moderate)
    Delta = 0.15f;
  else if (Severity == ECrimeSeverity::Major)
    Delta = 0.3f;

  float &History = DistrictCrimeHistory.FindOrAdd(DistrictID);
  History = FMath::Clamp(History + Delta, 0.0f, 1.0f);

  UE_LOG(LogTemp, Warning,
         TEXT("WorldMemory: Crime history for %s increased to %f"),
         *DistrictID.ToString(), History);
}

float UAxiomWorldMemorySubsystem::GetDistrictCrimeLevel(
    FName DistrictID) const {
  if (DistrictCrimeHistory.Contains(DistrictID)) {
    return DistrictCrimeHistory[DistrictID];
  }
  return 0.0f; // Peaceful area
}

void UAxiomWorldMemorySubsystem::SetAreaReputation(FName DistrictID,
                                                   FString Trait, float Value) {
  AreaHeatLevels.Add(DistrictID, Value);
  UE_LOG(LogTemp, Log,
         TEXT("WorldMemory: District %s now considered %s (Intensity: %f)"),
         *DistrictID.ToString(), *Trait, Value);
}
