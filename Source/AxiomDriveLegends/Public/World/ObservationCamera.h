#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "ObservationCamera.generated.h"

/**
 * Special Pawn for 'Observation Mode' that allows floating through the city
 * to observe AI persistence and world events without player interaction.
 */
UCLASS()
class AXIOMDRIVELEGENDS_API AObservationCamera : public APawn {
  GENERATED_BODY()

public:
  AObservationCamera();

  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
  class USpectatorPawnMovement *MovementComponent;

  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
  class UCameraComponent *CameraComponent;

protected:
  virtual void SetupPlayerInputComponent(
      class UInputComponent *PlayerInputComponent) override;

  void MoveForward(float Value);
  void MoveRight(float Value);
  void MoveUp(float Value);
};
