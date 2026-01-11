#include "System/AxiomPoliceSubsystem.h"
#include "Kismet/GameplayStatics.h"
#include "System/AxiomGameInstance.h"
#include "System/AxiomWeatherSubsystem.h"
#include "System/AxiomWorldMemorySubsystem.h"

void UAxiomPoliceSubsystem::Initialize(FSubsystemCollectionBase &Collection) {
  Super::Initialize(Collection);

  // Initialize Default Consequences
  TierConsequences.Add(EWantedLevel::L1_Warning, {100.0f, false, 0.0f, 1.0f});
  TierConsequences.Add(EWantedLevel::L2_Citation, {500.0f, true, 0.0f, 5.0f});
  TierConsequences.Add(EWantedLevel::S1_HighRisk,
                       {2500.0f, true, 300.0f, 25.0f});
  TierConsequences.Add(EWantedLevel::S2_Tactical,
                       {10000.0f, true, 900.0f, 100.0f});
  TierConsequences.Add(EWantedLevel::F_Lockdown,
                       {50000.0f, true, 3600.0f, 500.0f});
  TierConsequences.Add(EWantedLevel::X_NationalEmergency,
                       {250000.0f, true, 86400.0f, 2500.0f});

  UE_LOG(LogTemp, Log,
         TEXT("PoliceSubsystem: Global staffing density set (Mul: %.2f)"),
         GlobalStaffingMultiplier);
}

float UAxiomPoliceSubsystem::GetStaffingMultiplierForDistrict(
    FName DistrictID) {
  if (DistrictStaffingMultipliers.Contains(DistrictID)) {
    return DistrictStaffingMultipliers[DistrictID] * GlobalStaffingMultiplier;
  }
  return GlobalStaffingMultiplier;
}

void UAxiomPoliceSubsystem::ApplyConsequences() {
  UAxiomGameInstance *GI = Cast<UAxiomGameInstance>(GetGameInstance());
  if (!GI || CurrentWantedLevel == EWantedLevel::None)
    return;

  if (TierConsequences.Contains(CurrentWantedLevel)) {
    FWantedConsequences Cons = TierConsequences[CurrentWantedLevel];

    GI->AddFunds(-Cons.FineAmount);

    // Add repair costs for property damage
    if (TotalPropertyDamage > 0) {
      float RepairFine = TotalPropertyDamage * 1.5f; // Markup for city repairs
      GI->AddFunds(-RepairFine);
      UE_LOG(LogTemp, Error,
             TEXT("Police: Infrastructure Repair Fine Issued: -%.2f AXD"),
             RepairFine);
      TotalPropertyDamage = 0.0f; // Reset after billing
    }

    if (Cons.JailTimeSeconds > 0) {
      GI->bIsInJail = true;
      GI->RemainingSentenceTime = Cons.JailTimeSeconds;
      UE_LOG(LogTemp, Error,
             TEXT("Police: Player SENTENCED to %f seconds in jail."),
             Cons.JailTimeSeconds);
    }

    if (Cons.bImpoundVehicle) {
      GI->bIsVehicleImpounded = true;
      UE_LOG(LogTemp, Error, TEXT("Police: Vehicle IMPOUNDED/SEIZED."));

      // Logic: Despawn current vehicle if player is inside
      APawn *PlayerPawn = GI->GetFirstLocalPlayerController()->GetPawn();
      if (PlayerPawn &&
          PlayerPawn->IsA(AActor::StaticClass())) { // Mocking vehicle check
        UE_LOG(LogTemp, Warning,
               TEXT("Police: Forcibly removing player from vehicle for "
                    "impounding."));
        // GI->DespawnCurrentVehicle(); // Hypothetical call
      }
    }

    // Reputation/Street Heat impact
    GI->ReportSocialInfraction(Cons.ReputationPenalty);
  }

  CurrentWantedLevel = EWantedLevel::None;
  bIsEscalating = false;
}

bool UAxiomPoliceSubsystem::ShouldTriggerChase(ECrimeSeverity Severity,
                                               bool bWasReported,
                                               FName DistrictID) {
  bool bTriggersResponse = false;
  float LocalStaffing = GetStaffingMultiplierForDistrict(DistrictID);

  if (bWasReported || Severity == ECrimeSeverity::Major) {
    bTriggersResponse = true;
  } else {
    float Chance = FMath::FRand();
    if (Severity == ECrimeSeverity::Minor &&
        Chance < (MinorCrimeThreshold * LocalStaffing)) {
      bTriggersResponse = true;
    } else if (Severity == ECrimeSeverity::Moderate && Chance < LocalStaffing) {
      bTriggersResponse = true;
    }
  }

  if (bTriggersResponse) {
    ReportPlayerAction(Severity, true, TEXT("Crime Witnessed"));
  }

  return bTriggersResponse;
}

void UAxiomPoliceSubsystem::ReportPlayerAction(ECrimeSeverity Severity,
                                               bool bWasWitnessed,
                                               FString Reason) {
  if (!bWasWitnessed && Severity == ECrimeSeverity::Minor)
    return;

  bIsEscalating = true;
  ActiveEscalationReason = Reason;

  EWantedLevel TargetLevel = CurrentWantedLevel;

  // Escalation logic
  if (Severity == ECrimeSeverity::Major) {
    if (CurrentWantedLevel < EWantedLevel::S2_Tactical)
      TargetLevel = EWantedLevel::S2_Tactical;
    else if (CurrentWantedLevel == EWantedLevel::F_Lockdown)
      TargetLevel = EWantedLevel::X_NationalEmergency;
    else
      TargetLevel = EWantedLevel::F_Lockdown;
  } else if (Severity == ECrimeSeverity::Moderate) {
    if (CurrentWantedLevel < EWantedLevel::L2_Citation)
      TargetLevel = EWantedLevel::L2_Citation;
    else if (CurrentWantedLevel < EWantedLevel::S1_HighRisk)
      TargetLevel = EWantedLevel::S1_HighRisk;
    else
      TargetLevel = EWantedLevel::S2_Tactical;
  } else if (Severity == ECrimeSeverity::Minor) {
    if (CurrentWantedLevel == EWantedLevel::None)
      TargetLevel = EWantedLevel::L1_Warning;
  }

  if (TargetLevel > CurrentWantedLevel) {
    CurrentWantedLevel = TargetLevel;
    UE_LOG(LogTemp, Warning,
           TEXT("Police: Wanted level escalated to %d (Reason: %s)"),
           (uint8)CurrentWantedLevel, *Reason);

    // Register in World Memory
    if (GetWorld()) {
      UAxiomWorldMemorySubsystem *Memory =
          GetWorld()->GetSubsystem<UAxiomWorldMemorySubsystem>();
      if (Memory) {
        Memory->RegisterCrimeInDistrict(
            "General", Severity); // Should pass actual DistrictID here
      }
    }

    if (CurrentWantedLevel == EWantedLevel::X_NationalEmergency) {
      UE_LOG(
          LogTemp, Error,
          TEXT(
              "POLICE: NATIONAL EMERGENCY DECLARED! Fighter jets authorized."));
    }
  }
}

void UAxiomPoliceSubsystem::ReportPropertyDamage(float RepairCost, uint8 Tier) {
  TotalPropertyDamage += RepairCost;

  ECrimeSeverity Severity = ECrimeSeverity::Minor;
  FString Reason = TEXT("Vandalism");

  if (Tier == 1) { // Medium
    Severity = ECrimeSeverity::Moderate;
    Reason = TEXT("Commercial Property Damage");
  } else if (Tier >= 2) { // High/Infrastructure
    Severity = ECrimeSeverity::Major;
    Reason = TEXT("Infrastructure Sabotage");
  }

  ReportPlayerAction(Severity, true, Reason);

  UE_LOG(LogTemp, Warning,
         TEXT("Police: Property Damage Reported (Cost: %.2f, Tier: %d). Total: "
              "%.2f"),
         RepairCost, Tier, TotalPropertyDamage);
}

void UAxiomPoliceSubsystem::UpdateWantedDecay(float DeltaTime,
                                              bool bHasLineOfSight) {
  if (CurrentWantedLevel == EWantedLevel::None)
    return;

  // Weather Impact: Visibility affects line-of-sight detection
  UAxiomWeatherSubsystem *Weather =
      GetGameInstance()->GetSubsystem<UAxiomWeatherSubsystem>();
  bool bEffectiveLOS = bHasLineOfSight;
  if (Weather && Weather->GetVisibilityMultiplier() < 0.5f) {
    // In thick fog or storm, LoS is harder to maintain
    if (FMath::FRand() > Weather->GetVisibilityMultiplier())
      bEffectiveLOS = false;
  }

  if (!bEffectiveLOS) {
    DecayTimer += DeltaTime;
    float DecayThreshold = 15.0f; // L-levels
    if (CurrentWantedLevel >= EWantedLevel::S1_HighRisk)
      DecayThreshold = 60.0f;
    if (CurrentWantedLevel >= EWantedLevel::F_Lockdown)
      DecayThreshold = 180.0f;

    if (DecayTimer >= DecayThreshold) {
      CurrentWantedLevel = (EWantedLevel)((uint8)CurrentWantedLevel - 1);
      DecayTimer = 0.0f;
      UE_LOG(LogTemp, Log, TEXT("Police: Heat cooling down. New Level: %d"),
             (uint8)CurrentWantedLevel);
    }
  } else {
    DecayTimer = 0.0f; // Reset if spotted
  }
}
