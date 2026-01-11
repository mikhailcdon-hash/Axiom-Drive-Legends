#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MetaHumanCustomizerWidget.generated.h"

/**
 * UI for MetaHuman body sculpting (Height, Weight, Muscle).
 */
UCLASS()
class AXIOMDRIVELEGENDS_API UMetaHumanCustomizerWidget : public UUserWidget {
  GENERATED_BODY()

public:
  /** 150.0 to 210.0 cm */
  UFUNCTION(BlueprintCallable, Category = "Customization")
  void OnHeightChanged(float NewHeight);

  /** 0.0 to 1.0 (Slim to Heavy) */
  UFUNCTION(BlueprintCallable, Category = "Customization")
  void OnWeightChanged(float NewWeight);

  /** 0.0 to 1.0 (Soft to Ripped) */
  UFUNCTION(BlueprintCallable, Category = "Customization")
  void OnMuscleChanged(float NewMuscle);

  /** Saves DNA and initiates safehouse transition */
  UFUNCTION(BlueprintCallable, Category = "Customization")
  void FinalizeCharacter();

protected:
  UPROPERTY(BlueprintReadOnly, Category = "Customization")
  float CurrentHeight = 180.0f;

  UPROPERTY(BlueprintReadOnly, Category = "Customization")
  float CurrentWeight = 0.5f;

  UPROPERTY(BlueprintReadOnly, Category = "Customization")
  float CurrentMuscle = 0.5f;

  class AAxiomCharacter *GetPlayerCharacter() const;
};
