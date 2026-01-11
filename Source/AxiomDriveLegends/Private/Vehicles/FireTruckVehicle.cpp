#include "Vehicles/FireTruckVehicle.h"
#include "ChaosWheeledVehicleMovementComponent.h"
#include "Kismet/KismetSystemLibrary.h"

AFireTruckVehicle::AFireTruckVehicle() {
  // Heavy vehicle
  // GetVehicleMovementComponent()->Mass = 12000.0f;
}

void AFireTruckVehicle::Tick(float DeltaSeconds) {
  Super::Tick(DeltaSeconds);

  if (bIsDispatched) {
    float Dist = FVector::Dist(GetActorLocation(), Destination);
    if (Dist < 1000.0f) {
      UE_LOG(LogTemp, Log,
             TEXT("FireTruck: Arrived at scene. Starting suppression."));
      ExtinguishFire();
      bIsDispatched = false; // Stop moving
      GetVehicleMovementComponent()->SetHandbrakeInput(true);
    } else {
      // Mock Navigation: "Driving"
      // UE_LOG(LogTemp, Verbose, TEXT("FireTruck: En Route... Dist: %f"),
      // Dist);
    }
  }
}

void AFireTruckVehicle::DispatchTo(FVector TargetLocation) {
  Destination = TargetLocation;
  bIsDispatched = true;
  UE_LOG(LogTemp, Log,
         TEXT("FireTruck: Dispatch Received. Heading to coordinates."));
  GetVehicleMovementComponent()->SetHandbrakeInput(false);
  GetVehicleMovementComponent()->SetThrottleInput(1.0f); // Mock Go
}

void AFireTruckVehicle::ExtinguishFire() {
  // Mock logic: Look for "Fire" actors
  UE_LOG(LogTemp, Warning,
         TEXT("FireTruck: WATER CANNON ACTIVE! [Niagara FX Placeholder]"));
  // TArray<AActor*> Fires;
  // UGameplayStatics::GetAllActorsWithTag(GetWorld(), "Fire", Fires);
  // for(AActor* Fire : Fires) Fire->Destroy();
}
