#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "WaterInteractionComponent.generated.h"

/**
 * Component for vehicles to interact with Fluid Flux 3.0 and baked water
 * bodies.
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class AXIOMDRIVELEGENDS_API UWaterInteractionComponent
    : public UActorComponent {
  GENERATED_BODY()

public:
  UWaterInteractionComponent();

  /** Updates water displacement and splashes based on immersion depth */
  UFUNCTION(BlueprintCallable, Category = "Environment|Water")
  void UpdateInteraction(float Speed, float Depth);

protected:
  UPROPERTY(EditDefaultsOnly, Category = "Environment|Water")
  class UNiagaraSystem *SplashVFX;

  /** Scale of the wake effect behind the car */
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Environment|Water")
  float WakeScale = 1.0f;
};
