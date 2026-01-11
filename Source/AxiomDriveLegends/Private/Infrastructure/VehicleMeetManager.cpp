#include "Infrastructure/VehicleMeetManager.h"
#include "Kismet/GameplayStatics.h"
#include "Vehicles/PoliceVehicle.h"

AVehicleMeetManager::AVehicleMeetManager() {
  PrimaryActorTick.bCanEverTick = false;
}

void AVehicleMeetManager::StartMeet() {
  UE_LOG(LogTemp, Log, TEXT("Starting Vehicle Meet: Type %d"), (int32)MeetType);

  // Logic: Spawn NPCs in circle
  // int32 Count = 10;
  // for(int i=0; i<Count; ++i) { SpawnActor... }

  if (MeetType == EVehicleType::Legend) {
    UE_LOG(LogTemp, Log, TEXT("ALERT: High Value Trade Meet Started!"));
    RegisterPolicePatrol(); // High security
  }
}

void AVehicleMeetManager::RegisterPolicePatrol() {
  // Find all police
  TArray<AActor *> PoliceCars;
  UGameplayStatics::GetAllActorsOfClass(
      GetWorld(), APoliceVehicle::StaticClass(), PoliceCars);

  for (AActor *Actor : PoliceCars) {
    APoliceVehicle *Police = Cast<APoliceVehicle>(Actor);
    if (Police) {
      float Dist = FVector::Dist(Actor->GetActorLocation(), GetActorLocation());
      if (Dist < 50000.0f) // Nearby police
      {
        UE_LOG(LogTemp, Log, TEXT("Police unit dispatched to Meet location."));
        // In reality: Police->SetPatrolPoint(GetActorLocation());
      }
    }
  }
}

void AVehicleMeetManager::TriggerPoliceBust() {
  UE_LOG(LogTemp, Warning, TEXT("EVENT BUSTED! Police have arrived."));

  IncreaseTension(0.25f); // Busting a meet causes significant tension

  ScatterAttendees();
}

void AVehicleMeetManager::IncreaseTension(float Amount) {
  DistrictTension = FMath::Clamp(DistrictTension + Amount, 0.0f, 1.0f);
  UE_LOG(LogTemp, Log, TEXT("District Tension Increased to: %f"),
         DistrictTension);
}

void AVehicleMeetManager::ScatterAttendees() {
  if (DistrictTension > RiotThreshold) {
    UE_LOG(LogTemp, Warning, TEXT("RIOT STARTED! Crowd is fighting back!"));
    for (AActor *Actor : AttendingVehicles) {
      // Logic: Set AI State to Aggressive / Stand Ground
      UE_LOG(LogTemp, Log, TEXT("Attendee %s is joining the riot!"),
             *Actor->GetName());
      // If we had ANPCCharacter access here, we'd call JoinRiot()
    }
  } else {
    for (AActor *Actor : AttendingVehicles) {
      // Mock Logic: Set AI State to Flee
      UE_LOG(LogTemp, Log, TEXT("Attendee %s is fleeing!"), *Actor->GetName());
    }
  }

  // Cleanup Smart Objects
  UE_LOG(LogTemp, Log,
         TEXT("Meet Infrastructure (Music/Fireworks) Shutting Down."));
}
