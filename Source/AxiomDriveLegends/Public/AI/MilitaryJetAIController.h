#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "MilitaryJetAIController.generated.h"

/**
 * Advanced AI Controller for Military Jets.
 * Features predictive tracking and missile lock-on logic.
 */
UCLASS()
class AXIOMDRIVELEGENDS_API AMilitaryJetAIController : public AAIController {
  GENERATED_BODY()

public:
  AMilitaryJetAIController();

  virtual void Tick(float DeltaTime) override;

  /** Sets the target to pursue */
  UFUNCTION(BlueprintCallable, Category = "Military Jet AI")
  void SetPursuitTarget(AActor *Target);

protected:
  virtual void BeginPlay() override;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Military Jet AI")
  float MinFollowDistance = 5000.0f;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Military Jet AI")
  float MissileLockTime = 3.0f;

  UPROPERTY()
  AActor *CurrentTarget = nullptr;

  float CurrentLockProgress = 0.0f;

  void HandlePredictiveFlight(float DeltaTime);
  void HandleCombatLogic();
  void FireMissile();
};
