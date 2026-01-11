#pragma once

#include "CoreMinimal.h"
#include "Characters/AxiomCharacter.h"
#include "MallSecurityAI.generated.h"

/**
 * Security AI for shopping malls. Controls lockdowns and patrols restricted
 * zones.
 */
UCLASS() class AXIOMDRIVELEGENDS_API AMallSecurityAI : public AAxiomCharacter {
  GENERATED_BODY()

public:
  AMallSecurityAI();

  UFUNCTION(BlueprintCallable, Category = "Security")
  void InitiateMallLockdown();

  UFUNCTION(BlueprintCallable, Category = "Security")
  void CheckForTrespassers();

  /** Checks if an actor has the required clearance (Staff Pass) */
  UFUNCTION(BlueprintPure, Category = "Security")
  bool HasClearance(AActor *InActor) const;

protected:
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Security")
  float DetectionRadius = 1000.0f;

  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Security")
  bool bIsLockdownActive = false;

  virtual void Tick(float DeltaTime) override;
};
