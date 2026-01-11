#include "AI/MilitaryAIController.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"
#include "System/AxiomMilitarySubsystem.h"

AMilitaryAIController::AMilitaryAIController() {
  PrimaryActorTick.bCanEverTick = true;
}

void AMilitaryAIController::BeginPlay() { Super::BeginPlay(); }

void AMilitaryAIController::Tick(float DeltaTime) {
  Super::Tick(DeltaTime);

  if (CurrentTarget) {
    HandlePursuit();
  } else {
    HandlePatrol();

    // Check for player in range
    AActor *Player = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
    if (Player && FVector::Dist(GetPawn()->GetActorLocation(),
                                Player->GetActorLocation()) < DetectionRange) {
      // Mock LoS check
      CurrentTarget = Player;
    }
  }
}

void AMilitaryAIController::OnSensoryInputDetected(AActor *Source,
                                                   bool bIsSound) {
  if (!Source || !Source->IsPlayerControlled())
    return;

  UE_LOG(LogTemp, Warning, TEXT("MILITARY AI: %s detected from source %s!"),
         bIsSound ? TEXT("Sound") : TEXT("Visual"), *Source->GetName());
  CurrentTarget = Source;

  // Alert subsystem
  UAxiomMilitarySubsystem *Military =
      GetWorld()->GetSubsystem<UAxiomMilitarySubsystem>();
  if (Military) {
    Military->ReportTrespassing(Source);
  }
}

void AMilitaryAIController::HandlePatrol() {
  // Simplified patrol logic: move between nodes if we had them.
}

void AMilitaryAIController::HandlePursuit() {
  if (!CurrentTarget)
    return;

  MoveToActor(CurrentTarget, 200.0f);

  // If close enough, "attack" (mock)
  if (FVector::Dist(GetPawn()->GetActorLocation(),
                    CurrentTarget->GetActorLocation()) < 1000.0f) {
    UGameplayStatics::ApplyDamage(CurrentTarget, 10.0f, this, GetPawn(),
                                  nullptr);
  }
}
