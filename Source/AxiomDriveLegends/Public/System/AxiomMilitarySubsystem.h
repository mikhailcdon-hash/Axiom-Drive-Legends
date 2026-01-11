#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "AxiomMilitarySubsystem.generated.h"

/**
 * Subsystem for managing military base rules, security, and world state in The
 * Wastelands.
 */
UCLASS()
class AXIOMDRIVELEGENDS_API UAxiomMilitarySubsystem : public UWorldSubsystem {
  GENERATED_BODY()

public:
  UAxiomMilitarySubsystem();

  /** Reports trespassing into a restricted zone */
  UFUNCTION(BlueprintCallable, Category = "Military")
  void ReportTrespassing(AActor *Trespasser);

  /** Reports theft of high-value military assets */
  UFUNCTION(BlueprintCallable, Category = "Military")
  void ReportTheft(AActor *Thief, FName AssetID);

  /** Requests a hunter-killer jet to intercept a target */
  void RequestJetInterception(AActor *Target);

  /** Triggers the cleanup of military evidence and vehicles in the base */
  UFUNCTION(BlueprintCallable, Category = "Military")
  void TriggerCleanup();

  /** Returns true if the player is currently in an active military pursuit */
  UFUNCTION(BlueprintPure, Category = "Military")
  bool IsInActiveMilitaryPursuit() const { return bIsActivePursuit; }

private:
  UPROPERTY()
  bool bIsActivePursuit = false;

  void EscalateToFTier();
  void EscalateToXTier();
};
