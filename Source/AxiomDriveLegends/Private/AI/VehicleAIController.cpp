#include "AI/VehicleAIController.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Vehicles/AxiomVehicle.h"

AVehicleAIController::AVehicleAIController() {
  PrimaryActorTick.bCanEverTick = true;
}

void AVehicleAIController::BeginPlay() { Super::BeginPlay(); }

void AVehicleAIController::Tick(float DeltaTime) {
  Super::Tick(DeltaTime);

  if (bIsPanicked) {
    // Logic: Flee or drive erratically
  } else {
    CheckForObstructions();
    UpdatePathing(DeltaTime);
  }
}

void AVehicleAIController::CheckForObstructions() {
  AAxiomVehicle *ControlledVehicle = Cast<AAxiomVehicle>(GetPawn());
  if (!ControlledVehicle)
    return;

  FVector Start = ControlledVehicle->GetActorLocation();
  FVector End = Start + (ControlledVehicle->GetActorForwardVector() *
                         800.0f); // 8m lookahead

  TArray<AActor *> IgnoredActors;
  IgnoredActors.Add(ControlledVehicle);

  FHitResult Hit;
  bool bHit = UKismetSystemLibrary::SphereTraceSingle(
      this, Start, End, 100.0f,
      UEngineTypes::ConvertToTraceType(ECC_WorldDynamic), false, IgnoredActors,
      EDrawDebugTrace::None, Hit, true);

  if (bHit) {
    // Stop or slow down
    ControlledVehicle->GetVehicleMovementComponent()->SetTargetThrottle(0.0f);
    ControlledVehicle->GetVehicleMovementComponent()->SetBrakeInput(1.0f);
  }
}

void AVehicleAIController::UpdatePathing(float DeltaTime) {
  // Logic: Follow spline or lane markers
}

bool AVehicleAIController::ShouldYield() const {
  return false; // To be linked with TrafficRulesManager
}

void AVehicleAIController::ReactToEmergency(AActor *EmergencyVehicle) {
  bYieldingToEmergency = true;
  // Logic: Steer towards shoulder and stop
  UE_LOG(LogTemp, Log, TEXT("Traffic: Pulling over for emergency vehicle %s"),
         *EmergencyVehicle->GetName());
}

void AVehicleAIController::TriggerPanic() {
  bIsPanicked = true;
  UE_LOG(LogTemp, Warning, TEXT("Traffic: AI Panicking!"));
}
