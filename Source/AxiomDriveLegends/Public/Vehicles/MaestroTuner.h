#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MaestroTuner.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class AXIOMDRIVELEGENDS_API UMaestroTuner : public UActorComponent {
  GENERATED_BODY()

public:
  UMaestroTuner();

  /** Sends the player's text prompt to the Gemini 3 Pro API (Mock) and applies
   * the result */
  UFUNCTION(BlueprintCallable, Category = "AI Tuning")
  void ProcessNaturalLanguageRequest(AActor *TargetVehicle, FString Prompt);

protected:
  virtual void BeginPlay() override;

private:
  void ApplyPreset(AActor *Vehicle, FString PresetName);
};
