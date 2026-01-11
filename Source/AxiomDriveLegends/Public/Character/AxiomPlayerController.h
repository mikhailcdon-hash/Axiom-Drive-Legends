#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "InputMappingContext.h"
#include "AxiomPlayerController.generated.h"

UCLASS()
class AXIOMDRIVELEGENDS_API AAxiomPlayerController : public APlayerController {
  GENERATED_BODY()

public:
  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
  UInputMappingContext *DefaultMappingContext;

  virtual void BeginPlay() override;

  // Platform Specifics
  UFUNCTION(BlueprintCallable, Category = "Haptics")
  void PlayDualSenseHaptics(float Intensity, float Duration);

  UFUNCTION(BlueprintCallable, Category = "Haptics")
  void SetAdaptiveTriggerResistance(float Resistance);
};
