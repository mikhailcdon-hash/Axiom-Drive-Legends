#include "System/AxiomMilitarySubsystem.h"
#include "Kismet/GameplayStatics.h"
#include "System/AxiomGameInstance.h"
#include "System/AxiomPoliceSubsystem.h"

UAxiomMilitarySubsystem::UAxiomMilitarySubsystem() {}

void UAxiomMilitarySubsystem::ReportTrespassing(AActor *Trespasser) {
  if (!Trespasser || !Trespasser->IsPlayerControlled())
    return;

  UE_LOG(LogTemp, Warning,
         TEXT("MILITARY: Trespasser detected! Escalating to F-Tier."));
  EscalateToFTier();
}

void UAxiomMilitarySubsystem::ReportTheft(AActor *Thief, FName AssetID) {
  if (!Thief || !Thief->IsPlayerControlled())
    return;

  UE_LOG(LogTemp, Error,
         TEXT("MILITARY: Asset %s stolen! Escalating to X-Tier Threat!"),
         *AssetID.ToString());
  EscalateToXTier();
}

void UAxiomMilitarySubsystem::TriggerCleanup() {
  UE_LOG(
      LogTemp, Warning,
      TEXT("MILITARY: Initiating site cleanup. Removing assets and evidence."));

  // Logic: Find all military-tagged vehicles/evidence in Wastelands and despawn
  TArray<AActor *> MilitaryActors;
  UGameplayStatics::GetAllActorsWithTag(GetWorld(), FName("MilitaryAsset"),
                                        MilitaryActors);
  for (AActor *Actor : MilitaryActors) {
    Actor->Destroy();
  }
}

void UAxiomMilitarySubsystem::EscalateToFTier() {
  UAxiomPoliceSubsystem *Police =
      GetGameInstance()->GetSubsystem<UAxiomPoliceSubsystem>();
  if (Police) {
    Police->ReportPlayerAction(ECrimeSeverity::Major, true,
                               TEXT("Military Trespassing")); // Triggers F-Tier
    bIsActivePursuit = true;
  }
}

void UAxiomMilitarySubsystem::EscalateToXTier() {
  UAxiomPoliceSubsystem *Police =
      GetGameInstance()->GetSubsystem<UAxiomPoliceSubsystem>();
  if (Police) {
    // Manually push to X-Tier
    Police->ReportPlayerAction(ECrimeSeverity::Major, true,
                               TEXT("Military Theft Escalation"));
    Police->ReportPlayerAction(ECrimeSeverity::Major, true,
                               TEXT("Military Theft Escalation"));
    bIsActivePursuit = true;

    // Request Jet Interception
    AActor *Player = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
    RequestJetInterception(Player);
  }
}

void UAxiomMilitarySubsystem::RequestJetInterception(AActor *Target) {
  if (!Target)
    return;

  UE_LOG(LogTemp, Error,
         TEXT("MILITARY: Requesting Hunter-Killer Jet for target %s!"),
         *Target->GetName());

  // Logic: Spawn Hunter-Killer Jet and assign AI
  // FActorSpawnParameters SpawnParams;
  // AActor* Jet = GetWorld()->SpawnActor<AActor>(JetClass,
  // Target->GetActorLocation() + FVector(0,0,5000), FRotator::ZeroRotator,
  // SpawnParams); if (Jet) {
  //   AMilitaryJetAIController* AIC =
  //   GetWorld()->SpawnActor<AMilitaryJetAIController>(...); AIC->Possess(Jet);
  //   AIC->SetPursuitTarget(Target);
  // }
}
