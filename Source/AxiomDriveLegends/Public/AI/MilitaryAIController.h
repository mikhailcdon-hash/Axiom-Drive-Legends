#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "MilitaryAIController.generated.h"

/**
 * AI Controller for military NPCs (Convoys, Sentries).
 */
UCLASS()
class AXIOMDRIVELEGENDS_API AMilitaryAIController : public AAIController {
  GENERATED_BODY()

public:
  AMilitaryAIController();

  virtual void Tick(float DeltaTime) override;

  /** Reacts to sensory input (Sound/LoS) */
  UFUNCTION(BlueprintCallable, Category = "Military AI")
  void OnSensoryInputDetected(AActor *Source, bool bIsSound);

protected:
  virtual void BeginPlay() override;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Military AI")
  float DetectionRange = 5000.0f;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Military AI")
  bool bIsAggressive = true;

  void HandlePatrol();
  void HandlePursuit();

  AActor *CurrentTarget = nullptr;
};
