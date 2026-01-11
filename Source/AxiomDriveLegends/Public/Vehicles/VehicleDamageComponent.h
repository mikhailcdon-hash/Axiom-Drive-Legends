#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "VehicleDamageComponent.generated.h"

/**
 * Manages balanced vehicle damage, performance penalties, and crash
 * consequences.
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class AXIOMDRIVELEGENDS_API UVehicleDamageComponent : public UActorComponent {
  GENERATED_BODY()

public:
  UVehicleDamageComponent();

  /** Processes a collision impact */
  UFUNCTION(BlueprintCallable, Category = "Vehicles|Damage")
  void HandleImpact(float Impulse, FVector HitLocation);

protected:
  /** Threshold for a severe crash triggering medical consequences */
  UPROPERTY(EditDefaultsOnly, Category = "Vehicles|Damage")
  float SevereImpactThreshold = 5000.0f;

  /** Current performance penalty factors */
  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicles|Damage")
  float TopSpeedMultiplier = 1.0f;

  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicles|Damage")
  float SteeringPullAmount = 0.0f;

private:
  void ApplyPerformancePentalty(float Severity);
  void TriggerMedicalEmercency();
};
