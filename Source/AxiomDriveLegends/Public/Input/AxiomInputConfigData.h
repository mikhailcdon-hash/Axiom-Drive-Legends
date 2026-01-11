#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "InputAction.h"
#include "AxiomInputConfigData.generated.h"

/**
 * Data Asset to hold Input Actions for Enhanced Input.
 * Assign these in the Editor.
 */
UCLASS(BlueprintType, Const)
class AXIOMDRIVELEGENDS_API UAxiomInputConfigData : public UDataAsset {
  GENERATED_BODY()

public:
  // Character Inputs
  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input | Character")
  UInputAction *InputMove;

  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input | Character")
  UInputAction *InputLook;

  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input | Character")
  UInputAction *InputJump;

  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input | Character")
  UInputAction *InputCrouch;

  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input | Character")
  UInputAction *InputSprint;

  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input | Character")
  UInputAction *InputInteract;

  // Vehicle Inputs
  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input | Vehicle")
  UInputAction *InputThrottle;

  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input | Vehicle")
  UInputAction *InputSteer;

  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input | Vehicle")
  UInputAction *InputBrake;

  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input | Vehicle")
  UInputAction *InputHandbrake;

  // Combat Inputs
  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input | Combat")
  UInputAction *InputFire;

  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input | Combat")
  UInputAction *InputADS;

  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input | Combat")
  UInputAction *InputReload;

  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input | Combat")
  UInputAction *InputCover;

  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input | Combat")
  UInputAction *InputMelee;

  // Drive-By
  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input | Drive-By")
  UInputAction *InputDriveBy; // Toggle/Hold

  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input | Drive-By")
  UInputAction *InputQuickDrop;

  // UI / Camera
  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input | UI")
  UInputAction *InputWeaponWheel;

  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input | Camera")
  UInputAction *InputZoom;
};
