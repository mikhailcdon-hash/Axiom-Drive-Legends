#include "AI/MilitaryJetAIController.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"

AMilitaryJetAIController::AMilitaryJetAIController() {
  PrimaryActorTick.bCanEverTick = true;
}

void AMilitaryJetAIController::BeginPlay() { Super::BeginPlay(); }

void AMilitaryJetAIController::Tick(float DeltaTime) {
  Super::Tick(DeltaTime);

  if (CurrentTarget) {
    HandlePredictiveFlight(DeltaTime);
    HandleCombatLogic();
  }
}

void AMilitaryJetAIController::SetPursuitTarget(AActor *Target) {
  CurrentTarget = Target;
  CurrentLockProgress = 0.0f;
  UE_LOG(LogTemp, Warning, TEXT("JET AI: Target Locked! Engaging %s."),
         Target ? *Target->GetName() : TEXT("None"));
}

void AMilitaryJetAIController::HandlePredictiveFlight(float DeltaTime) {
  if (!CurrentTarget || !GetPawn())
    return;

  // Predictive tracking: Aim ahead of target based on velocity
  FVector TargetVel = CurrentTarget->GetVelocity();
  FVector PredictedPos =
      CurrentTarget->GetActorLocation() + (TargetVel * 2.0f); // 2 seconds ahead

  FVector Direction =
      (PredictedPos - GetPawn()->GetActorLocation()).GetSafeNormal();
  FRotator TargetRot = Direction.Rotation();

  // Smooth rotation
  FRotator NewRot =
      FMath::Lerp(GetPawn()->GetActorRotation(), TargetRot, DeltaTime * 2.5f);
  GetPawn()->SetActorRotation(NewRot);

  // Maintain speed (mock flight)
  GetPawn()->AddActorWorldOffset(GetPawn()->GetActorForwardVector() * 5000.0f *
                                 DeltaTime);
}

void AMilitaryJetAIController::HandleCombatLogic() {
  if (!CurrentTarget)
    return;

  float Distance = FVector::Dist(GetPawn()->GetActorLocation(),
                                 CurrentTarget->GetActorLocation());

  // Lock-on logic
  if (Distance < 15000.0f) {
    CurrentLockProgress += GetWorld()->GetDeltaSeconds();
    if (CurrentLockProgress >= MissileLockTime) {
      FireMissile();
      CurrentLockProgress = 0.0f;
    }
  } else {
    CurrentLockProgress =
        FMath::Max(0.0f, CurrentLockProgress - GetWorld()->GetDeltaSeconds());
  }
}

void AMilitaryJetAIController::FireMissile() {
  UE_LOG(LogTemp, Error, TEXT("JET AI: MISSILE AWAY! Target: %s"),
         *CurrentTarget->GetName());
  // Mock damage directly if we don't have a missile actor
  UGameplayStatics::ApplyDamage(CurrentTarget, 50.0f, this, GetPawn(), nullptr);
}
