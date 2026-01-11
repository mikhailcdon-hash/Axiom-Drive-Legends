#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "VehicleAIController.generated.h"

/**
 * Advanced AI Controller for city traffic.
 * Manages rule-following, dynamic avoidance, and emergency reactions.
 */
UCLASS()
class AXIOMDRIVELEGENDS_API AVehicleAIController : public AAIController {
  GENERATED_BODY()

public:
  AVehicleAIController();

  /** Checks if the vehicle should stop (Traffic light, obstruction, pedestrian)
   */
  UFUNCTION(BlueprintCallable, Category = "Traffic AI")
  bool ShouldYield() const;

  /** Reacts to emergency vehicles (pulls over) */
  UFUNCTION(BlueprintCallable, Category = "Traffic AI")
  void ReactToEmergency(AActor *EmergencyVehicle);

  /** Triggers a 'Panic' state during explosions or police chases */
  UFUNCTION(BlueprintCallable, Category = "Traffic AI")
  void TriggerPanic();

protected:
  virtual void Tick(float DeltaTime) override;
  virtual void BeginPlay() override;

private:
  bool bIsPanicked = false;
  bool bYieldingToEmergency = false;

  void UpdatePathing(float DeltaTime);
  void CheckForObstructions();
};
