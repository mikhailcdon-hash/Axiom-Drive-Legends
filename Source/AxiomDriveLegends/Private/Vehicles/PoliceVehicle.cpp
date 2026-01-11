#include "Vehicles/PoliceVehicle.h"
#include "ChaosWheeledVehicleMovementComponent.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Vehicles/AxiomVehicle.h"

APoliceVehicle::APoliceVehicle() {
  // Police stats might be higher acc but lower top speed
  Acceleration = 1200.0f;
  TopSpeed = MaxChaseSpeedKmh;
}

void APoliceVehicle::Tick(float DeltaSeconds) {
  Super::Tick(DeltaSeconds);

  // State Logic
  switch (CurrentState) {
  case EPoliceState::Pursuit: {
    if (!PursuitTarget) {
      CurrentState = EPoliceState::Patrol;
      return;
    }

    // Check Target Speed
    FVector TargetVelocity = PursuitTarget->GetVelocity();
    float TargetSpeedCms = TargetVelocity.Size();
    float TargetSpeedKmh = TargetSpeedCms * 0.036f;

    // Logic: If player goes > 180, cop gives up.
    if (TargetSpeedKmh > MaxChaseSpeedKmh) {
      DisengagePursuit();
    } else {
      // Check for modifications
      AAxiomVehicle *TargetCar = Cast<AAxiomVehicle>(PursuitTarget);
      if (TargetCar && TargetCar->ModificationLevel > 50) {
        CallReinforcements();
      }
    }
    break;
  }
  case EPoliceState::RespondToDisturbance:
    // UE_LOG(LogTemp, Log, TEXT("Police Responding to Disturbance..."));
    break;
  case EPoliceState::Patrol:
    break;
  }
}

void APoliceVehicle::DisengagePursuit() {
  PursuitTarget = nullptr;
  CurrentState = EPoliceState::Patrol;
  UE_LOG(LogTemp, Warning,
         TEXT("Police: Target too fast (%f km/h)! Disengaging. Switching to "
              "Patrol."),
         MaxChaseSpeedKmh);

  // Stop vehicle or patrol
  GetVehicleMovementComponent()->SetThrottleInput(0.0f);
  GetVehicleMovementComponent()->SetBrakeInput(1.0f);
}

void APoliceVehicle::HearNoise(FVector Location, FString NoiseType) {
  if (CurrentState == EPoliceState::Pursuit)
    return; // Busy

  float Distance = FVector::Dist(GetActorLocation(), Location);
  if (Distance <= AwarenessRadius) {
    UE_LOG(LogTemp, Log,
           TEXT("Police AI Heard Noise: %s at Distance %f. Responding."),
           *NoiseType, Distance);
    CurrentState = EPoliceState::RespondToDisturbance;
    // MoveTo(Location); // Placeholder
  }
}

void APoliceVehicle::OnNightShiftStarted() {
  AwarenessRadius = 10000.0f; // Double range at night
  UE_LOG(LogTemp, Log,
         TEXT("Police AI: Night Shift Started. Awareness Radius increased to "
              "10000."));
}

void APoliceVehicle::CallReinforcements() {
  UE_LOG(LogTemp, Error,
         TEXT("POLICE UNIT %s OUTNUMBERED/TARGET HIGH THREAT! Calling Riot "
              "Reinforcements (SWAT/SUV)!"),
         *GetName());
  // TODO: Spawn APoliceSUV or set GameState to RIOT_MODE
}

void APoliceVehicle::CheckForArmedSuspects() {
  if (CurrentState == EPoliceState::Pursuit)
    return;

  UAxiomGameInstance *GI = Cast<UAxiomGameInstance>(GetGameInstance());
  if (GI && GI->EquippedWeapon != EWeaponType::None) {
    // Simple mock: If player has weapon and is close, PURSUIT!
    APawn *PlayerPawn = GetWorld()->GetFirstPlayerController()->GetPawn();
    if (PlayerPawn &&
        FVector::Dist(GetActorLocation(), PlayerPawn->GetActorLocation()) <
            AwarenessRadius) {
      UE_LOG(LogTemp, Warning,
             TEXT("Police: ARMED SUSPECT DETECTED! Engaging!"));
      PursuitTarget = PlayerPawn;
      CurrentState = EPoliceState::Pursuit;
    }
  }
}

void APoliceVehicle::DispatchProtect(AActor *Vip) {
  if (!Vip)
    return;
  ProtectedVip = Vip;
  CurrentState = EPoliceState::Protect;
  PursuitTarget = nullptr;
  UE_LOG(LogTemp, Log, TEXT("Police: DISPATCHED TO PROTECT VIP %s"),
         *Vip->GetName());
}

void APoliceVehicle::CheckForThreats() {
  if (!ProtectedVip) {
    CurrentState = EPoliceState::Patrol;
    return;
  }
}

void APoliceVehicle::CheckVipLegality() {
  if (!ProtectedVip)
    return;

  UAxiomGameInstance *GI = Cast<UAxiomGameInstance>(GetGameInstance());
  if (GI && GI->EquippedWeapon != EWeaponType::None) {
    UE_LOG(LogTemp, Error,
           TEXT("Police: VIP IS ARMED! BETRAYAL PROTOCOL ENGAGED!"));
    PursuitTarget = ProtectedVip;
    ProtectedVip = nullptr;
    CurrentState = EPoliceState::Pursuit;
  }
}

void APoliceVehicle::CheckPlateStatus(AAxiomVehicle *Vehicle) {
  if (!Vehicle)
    return;

  // Find license plate component on the vehicle
  ULicensePlateComponent *PlateComp =
      Vehicle->FindComponentByClass<ULicensePlateComponent>();

  if (!PlateComp || !PlateComp->HasPlate()) {
    // Vehicle has no plate - increase suspicion
    UE_LOG(LogTemp, Warning,
           TEXT("Police: Vehicle has NO LICENSE PLATE! Initiating stop."));

    // Higher chance of pursuit for missing plate
    if (FMath::RandRange(0.0f, 1.0f) > 0.3f) { // 70% chance to pursue
      PursuitTarget = Vehicle;
      CurrentState = EPoliceState::Pursuit;
      UE_LOG(LogTemp, Warning,
             TEXT("Police: PURSUIT INITIATED - Missing Plate"));
    }
  }
}
