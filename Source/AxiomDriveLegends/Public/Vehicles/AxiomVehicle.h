#pragma once

#include "CoreMinimal.h"
#include "WheeledVehiclePawn.h"
#include "AxiomVehicle.generated.h"

/**
 * AxiomDrive high-performance vehicle base class.
 * Uses Chaos Vehicle Physics.
 */
UCLASS()
class AXIOMDRIVELEGENDS_API AAxiomVehicle : public AWheeledVehiclePawn {
  GENERATED_BODY()

public:
  AAxiomVehicle();

  // Custom Vehicle Stats
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Axiom|Stats")
  float TopSpeed = 300.0f;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Axiom|Stats")
  float Acceleration = 1000.0f;

  // Physics Collision Handling
  UFUNCTION()
  void OnMeshHit(UPrimitiveComponent *HitComponent, AActor *OtherActor,
                 UPrimitiveComponent *OtherComp, FVector NormalImpulse,
                 const FHitResult &Hit);

  /** Score (0-100) representing how modified the car is. */
  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tuning")
  int32 ModificationLevel = 0;

  /** Scans attached Parts and updates Mass/Drag */
  UFUNCTION(BlueprintCallable, Category = "Tuning")
  void RecalculateStats();

  /** Applies a steering penalty (0.0 to 1.0) due to fatigue/damage */
  UFUNCTION(BlueprintCallable, Category = "Survival")
  void SetSteeringDebuff(float Amount);

  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
  class UAxiomInputConfigData *InputConfig;

  // Right-Hand Drive Configuration
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle|RHD")
  bool bIsRightHandDrive = true; // Default to RHD for LHT world

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle|RHD")
  FVector DriverSeatOffset = FVector(0.0f, 80.0f, 0.0f); // Right side offset

  UFUNCTION(BlueprintCallable, Category = "Vehicle|RHD")
  FVector GetDriverDoorPosition() const;

  UFUNCTION(BlueprintCallable, Category = "Vehicle|RHD")
  bool IsRightHandDrive() const { return bIsRightHandDrive; }

  // Realism Layer
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Axiom|Realism")
  float FuelLevel = 100.0f; // 0-100%

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Axiom|Realism")
  float FuelConsumptionRate = 0.01f; // Base units per second at idle

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Axiom|Realism")
  float TireIntegrity = 1.0f; // 1.0 to 0.0

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Axiom|Realism")
  float BrakeWear = 0.0f; // 0.0 to 1.0 (failure at 1.0)

protected:
  virtual void BeginPlay() override;
  virtual void Tick(float DeltaSeconds) override;
  virtual void SetupPlayerInputComponent(
      class UInputComponent *PlayerInputComponent) override;

  // Input Handlers
  void Input_Throttle(const struct FInputActionValue &Value);
  void Input_Steer(const struct FInputActionValue &Value);
  void Input_Brake(const struct FInputActionValue &Value);
  void Input_Handbrake(const struct FInputActionValue &Value);

  float CurrentSteeringDebuff = 0.0f;

private:
  /** Checks if we should smash through the object based on speed and type */
  void HandleOneWayCollision(AActor *OtherActor);
};
