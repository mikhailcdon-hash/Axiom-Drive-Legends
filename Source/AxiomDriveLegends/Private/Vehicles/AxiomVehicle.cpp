#include "Vehicles/AxiomVehicle.h"
#include "ChaosWheeledVehicleMovementComponent.h"
#include "Components/BoxComponent.h"
#include "EnhancedInputComponent.h"
#include "Input/AxiomInputConfigData.h"
#include "Vehicles/VehiclePartComponent.h"

AAxiomVehicle::AAxiomVehicle() {
  // Enable high precision physics updates?
  // Chaos handles LWC natively in 5.x.
}

void AAxiomVehicle::BeginPlay() {
  Super::BeginPlay();

  // Register Hit Event
  if (GetMesh()) {
    GetMesh()->OnComponentHit.AddDynamic(this, &AAxiomVehicle::OnMeshHit);
  }
}


void AAxiomVehicle::SetupPlayerInputComponent(
    UInputComponent *PlayerInputComponent) {
  Super::SetupPlayerInputComponent(PlayerInputComponent);

  // Get Enhanced Input Component
  if (UEnhancedInputComponent *PEI =
          Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
    if (InputConfig) {
      // Bind Actions
      PEI->BindAction(InputConfig->InputThrottle, ETriggerEvent::Triggered,
                      this, &AAxiomVehicle::Input_Throttle);
      PEI->BindAction(InputConfig->InputThrottle, ETriggerEvent::Completed,
                      this, &AAxiomVehicle::Input_Throttle);

      PEI->BindAction(InputConfig->InputSteer, ETriggerEvent::Triggered, this,
                      &AAxiomVehicle::Input_Steer);
      PEI->BindAction(InputConfig->InputSteer, ETriggerEvent::Completed, this,
                      &AAxiomVehicle::Input_Steer);

      PEI->BindAction(InputConfig->InputBrake, ETriggerEvent::Triggered, this,
                      &AAxiomVehicle::Input_Brake);
      PEI->BindAction(InputConfig->InputBrake, ETriggerEvent::Completed, this,
                      &AAxiomVehicle::Input_Brake);

      PEI->BindAction(InputConfig->InputHandbrake, ETriggerEvent::Triggered,
                      this, &AAxiomVehicle::Input_Handbrake);
      PEI->BindAction(InputConfig->InputHandbrake, ETriggerEvent::Completed,
                      this, &AAxiomVehicle::Input_Handbrake);
    }
  }
}

void AAxiomVehicle::Input_Throttle(const FInputActionValue &Value) {
  float ThrottleInput = Value.Get<float>();
  if (FuelLevel <= 0.0f)
    ThrottleInput = 0.0f;
  GetVehicleMovement()->SetThrottleInput(ThrottleInput);
}

void AAxiomVehicle::Input_Steer(const FInputActionValue &Value) {
  float Steering = Value.Get<float>();
  // Apply Debuff (from tire damage or character fatigue)
  if (CurrentSteeringDebuff > 0.0f) {
    Steering *= (1.0f - CurrentSteeringDebuff);
  }
  GetVehicleMovement()->SetSteeringInput(Steering);
}

void AAxiomVehicle::Input_Brake(const FInputActionValue &Value) {
  float BrakeInput = Value.Get<float>();

  // Brake wear increases when braking hard at high speed
  if (BrakeInput > 0.5f) {
    BrakeWear += 0.0001f * BrakeInput;
  }

  // Brake failure logic
  if (BrakeWear >= 1.0f)
    BrakeInput = 0.0f;

  GetVehicleMovement()->SetBrakeInput(BrakeInput);
}

void AAxiomVehicle::Input_Handbrake(const FInputActionValue &Value) {
  GetVehicleMovement()->SetHandbrakeInput(Value.Get<bool>());
}

void AAxiomVehicle::Tick(float DeltaSeconds) {
  Super::Tick(DeltaSeconds);

  UChaosWheeledVehicleMovementComponent *MoveComp = GetVehicleMovement();
  if (!MoveComp)
    return;

  float ForwardSpeed = FMath::Abs(MoveComp->GetForwardSpeed()) * 0.036f; // Kmh
  float Throttle = MoveComp->GetThrottleInput();

  // 1. Fuel Consumption
  if (FuelLevel > 0.0f) {
    float ConsumptionFactor =
        1.0f + (Throttle * 2.0f) + (ForwardSpeed / 100.0f);
    FuelLevel =
        FMath::Max(0.0f, FuelLevel - (FuelConsumptionRate * ConsumptionFactor *
                                      DeltaSeconds));
  } else {
    MoveComp->SetThrottleInput(0.0f);
  }

  // 2. Tire Degradation
  float WearFactor = (ForwardSpeed / 200.0f);
  if (MoveComp->GetHandbrakeInput())
    WearFactor *= 5.0f;

  TireIntegrity =
      FMath::Max(0.0f, TireIntegrity - (0.00001f * WearFactor * DeltaSeconds));

  // 3. Performance Penalties
  if (TireIntegrity < 0.5f) {
    CurrentSteeringDebuff =
        FMath::Clamp(1.0f - (TireIntegrity * 2.0f), 0.0f, 0.5f);
  }
}

void AAxiomVehicle::OnMeshHit(UPrimitiveComponent *HitComponent,
                              AActor *OtherActor,
                              UPrimitiveComponent *OtherComp,
                              FVector NormalImpulse, const FHitResult &Hit) {
  if (OtherActor && OtherActor != this) {
    HandleOneWayCollision(OtherActor);
  }
}

void AAxiomVehicle::HandleOneWayCollision(AActor *OtherActor) {
  // Logic: If moving fast enough, and object is "OneWayDestructible", destroy
  // it or disable collision.

  UChaosWheeledVehicleMovementComponent *MoveComp =
      Cast<UChaosWheeledVehicleMovementComponent>(GetMovementComponent());
  if (!MoveComp)
    return;

  float Speed = MoveComp->GetForwardSpeed(); // cm/s
  float SpeedKmh = FMath::Abs(Speed) * 0.036f;

  if (SpeedKmh > 50.0f) // Threshold
  {
    // Check tag or profile
    if (OtherActor->ActorHasTag("Destructible") ||
        OtherActor->ActorHasTag("OneWay")) {
      // SMASH!
      // For visual effect: Spawn particles, play sound

      // Gameplay: Destroy or Impulse
      auto *OtherPrim =
          Cast<UPrimitiveComponent>(OtherActor->GetRootComponent());
      if (OtherPrim && OtherPrim->IsSimulatingPhysics()) {
        // Add massive impulse away
        FVector ImpulseDir = GetActorForwardVector();
        OtherPrim->AddImpulse(ImpulseDir * 100000.0f);
      } else {
        OtherActor->Destroy();
      }
    }
  }
}

FVector AAxiomVehicle::GetDriverDoorPosition() const {
  // Calculate driver door position based on RHD/LHD configuration
  FVector BasePosition = GetActorLocation();

  if (bIsRightHandDrive) {
    // RHD: Driver door on right side
    FVector RightOffset = GetActorRightVector() * DriverSeatOffset.Y;
    return BasePosition + RightOffset + FVector(0.0f, 0.0f, DriverSeatOffset.Z);
  } else {
    // LHD: Driver door on left side
    FVector LeftOffset = GetActorRightVector() * -DriverSeatOffset.Y;
    return BasePosition + LeftOffset + FVector(0.0f, 0.0f, DriverSeatOffset.Z);
  }
}
