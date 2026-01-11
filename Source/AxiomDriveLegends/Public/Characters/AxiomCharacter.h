#pragma once

// clang-format off
#include "CoreMinimal.h"
#include "Characters/AxiomIdentityTypes.h"
#include "Data/ClothingDataAsset.h"
#include "Data/JewelryDataAsset.h"
#include "GameFramework/Character.h"
#include "Characters/VitalsComponent.h"
#include "Components/LineBatchComponent.h"
#include "AxiomCharacter.generated.h"
// clang-format on

UCLASS()
class AXIOMDRIVELEGENDS_API AAxiomCharacter : public ACharacter {
  GENERATED_BODY()

public:
  AAxiomCharacter();

  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
  class USpringArmComponent *CameraBoom;

  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
  class UCameraComponent *FollowCamera;

  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Survival")
  class UVitalsComponent *VitalsComponent;

  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
  class UAxiomInputConfigData *InputConfig;

  /** Base Turn rate, in deg/sec. Other scaling may happen in LookUp/Turn */
  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera)
  float BaseTurnRate;

  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera)
  float BaseLookUpRate;

protected:
  virtual void BeginPlay() override;
  virtual void Tick(float DeltaTime) override;
  virtual void SetupPlayerInputComponent(
      class UInputComponent *PlayerInputComponent) override;

  virtual float TakeDamage(float DamageAmount,
                           struct FDamageEvent const &DamageEvent,
                           class AController *EventInstigator,
                           AActor *DamageCauser) override;

  void HandleDeath();

  // Input Handlers (Enhanced Input)
  void Input_Move(const struct FInputActionValue &Value);
  void Input_Look(const struct FInputActionValue &Value);

  // Combat Handlers
  void Input_Fire(const struct FInputActionValue &Value);
  void Input_ADS(const struct FInputActionValue &Value);
  void Input_Reload(const struct FInputActionValue &Value);
  void Input_Cover(const struct FInputActionValue &Value);
  void Input_DriveBy(const struct FInputActionValue &Value);
  void Input_WeaponWheel(const struct FInputActionValue &Value);

  // Wardrobe System
  UFUNCTION(BlueprintCallable, Category = "Wardrobe")
  void EquipClothingItem(FClothingItem Item);

  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Wardrobe")
  TMap<EClothingCategory, FClothingItem> EquippedWardrobe;

  // Body Sculpting
  UFUNCTION(BlueprintCallable, Category = "Customization")
  void UpdateBodyProportions(float Height, float Weight, float Muscle);

  UFUNCTION(BlueprintCallable, Category = "Customization")
  void ApplyBodyDNA(FString DNAString);

  // Bling System
  UFUNCTION(BlueprintCallable, Category = "Jewelry")
  void EquipJewelry(FJewelryItem Item);

  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Jewelry")
  TMap<EJewelrySlot, FJewelryItem> EquippedJewelry;

  // Identity & Reputation
  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Identity")
  FReputationStats Reputation;

  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Identity")
  TArray<FTattooData> AppliedTattoos;

  UFUNCTION(BlueprintCallable, Category = "Identity")
  void ApplyTattoo(FTattooData Tattoo);

  UFUNCTION(BlueprintCallable, Category = "Identity")
  void UpdateReputationFromOutfit();

protected:
  /** Updates Substrate fabric properties based on equipped items */
  void UpdateFabricMaterials();

  // Combat State
  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
  bool bIsAiming = false;

  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
  bool bInDriveBy = false;

  UPROPERTY(EditDefaultsOnly, Category = "Combat")
  float DefaultFOV = 90.0f;

  UPROPERTY(EditDefaultsOnly, Category = "Combat")
  float AimFOV = 60.0f;

  // Legacy Handlers kept for compilation if needed, but replaced by above.
  void MoveForward(float Value);
  void MoveRight(float Value);
  void TurnAtRate(float Rate);
  void LookUpAtRate(float Rate);
  void StartSprint();
  void StopSprint();
  void Interact();

private:
  float DefaultWalkSpeed = 600.0f;
  float SprintSpeed = 1000.0f;
};
