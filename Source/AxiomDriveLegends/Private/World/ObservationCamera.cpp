#include "World/ObservationCamera.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpectatorPawnMovement.h"

AObservationCamera::AObservationCamera() {
  PrimaryActorTick.bCanEverTick = true;

  MovementComponent =
      CreateDefaultSubobject<USpectatorPawnMovement>(TEXT("MovementComponent"));
  CameraComponent =
      CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComponent"));
  RootComponent = CameraComponent;
}

void AObservationCamera::SetupPlayerInputComponent(
    UInputComponent *PlayerInputComponent) {
  Super::SetupPlayerInputComponent(PlayerInputComponent);

  PlayerInputComponent->BindAxis("MoveForward", this,
                                 &AObservationCamera::MoveForward);
  PlayerInputComponent->BindAxis("MoveRight", this,
                                 &AObservationCamera::MoveRight);
  PlayerInputComponent->BindAxis("MoveUp", this, &AObservationCamera::MoveUp);
}

void AObservationCamera::MoveForward(float Value) {
  AddMovementInput(GetActorForwardVector(), Value);
}

void AObservationCamera::MoveRight(float Value) {
  AddMovementInput(GetActorRightVector(), Value);
}

void AObservationCamera::MoveUp(float Value) {
  AddMovementInput(GetActorUpVector(), Value);
}
