#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "AxiomPoliceSubsystem.generated.h"

UENUM(BlueprintType)
enum class EWantedLevel : uint8 {
  None,
  L1_Warning,
  L2_Citation,
  S1_HighRisk,
  S2_Tactical,
  F_Lockdown,
  X_NationalEmergency
};

USTRUCT(BlueprintType)
struct FWantedConsequences {
  GENERATED_BODY()

  UPROPERTY(EditAnywhere, BlueprintReadWrite)
  float FineAmount = 0.0f;

  UPROPERTY(EditAnywhere, BlueprintReadWrite)
  bool bImpoundVehicle = false;

  UPROPERTY(EditAnywhere, BlueprintReadWrite)
  float JailTimeSeconds = 0.0f;

  UPROPERTY(EditAnywhere, BlueprintReadWrite)
  float ReputationPenalty = 0.0f;
};

UENUM(BlueprintType)
enum class ECrimeSeverity : uint8 {
  Minor,    // Speeding, reckless driving, hitting objects
  Moderate, // Hitting NPCs, minor theft
  Major     // Store robbery, grand theft auto, extreme heat
};

/**
 * Subsystem for managing police response, staffing levels, and dispatch logic.
 */
UCLASS()
class AXIOMDRIVELEGENDS_API UAxiomPoliceSubsystem
    : public UGameInstanceSubsystem {
  GENERATED_BODY()

public:
  virtual void Initialize(FSubsystemCollectionBase &Collection) override;

  /** Determines if a crime should result in a police response based on staffing
   */
  UFUNCTION(BlueprintPure, Category = "Police")
  bool ShouldTriggerChase(ECrimeSeverity Severity, bool bWasReported,
                          FName DistrictID);

  /** Current Wanted Level */
  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Police")
  EWantedLevel CurrentWantedLevel = EWantedLevel::None;

  /** Escalates wanted level based on action */
  UFUNCTION(BlueprintCallable, Category = "Police")
  void ReportPlayerAction(ECrimeSeverity Severity, bool bWasWitnessed,
                          FString Reason);

  /** Reports property damage to track total fines */
  UFUNCTION(BlueprintCallable, Category = "Police")
  void ReportPropertyDamage(float RepairCost, uint8 Tier);

  /** Called periodically to update wanted decay */
  void UpdateWantedDecay(float DeltaTime, bool bHasLineOfSight);

  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Police")
  float TotalPropertyDamage = 0.0f;

  /** Applies consequences based on current level */
  UFUNCTION(BlueprintCallable, Category = "Police")
  void ApplyConsequences();

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Police")
  TMap<EWantedLevel, FWantedConsequences> TierConsequences;

  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Police")
  FString ActiveEscalationReason;

  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Police")
  bool bIsEscalating = false;

  /** District-specific staffing modifiers */
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Police")
  TMap<FName, float> DistrictStaffingMultipliers;

  /** Returns effective staffing density for a specific area */
  UFUNCTION(BlueprintPure, Category = "Police")
  float GetStaffingMultiplierForDistrict(FName DistrictID);

  /** Current staffing level modifier (0.0 = ghost town, 1.0 = heavy patrol) */
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Police")
  float GlobalStaffingMultiplier = 0.3f; // Defaults to "Under-staffed"

  /** Staffing impact on minor crimes */
  UPROPERTY(EditAnywhere, Category = "Police")
  float MinorCrimeThreshold = 0.7f;

private:
  float DecayTimer = 0.0f;
};
