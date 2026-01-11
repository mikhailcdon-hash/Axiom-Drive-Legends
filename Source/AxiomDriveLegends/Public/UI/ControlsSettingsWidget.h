#pragma once

// clang-format off
#include "Blueprint/UserWidget.h"
#include "Components/CheckBox.h"
#include "Components/ScrollBox.h"
#include "Components/Slider.h"
#include "CoreMinimal.h"
#include "System/GameSettings.h"
#include "ControlsSettingsWidget.generated.h"
// clang-format on

/**
 * Controls settings tab widget
 */
UCLASS()
class AXIOMDRIVELEGENDS_API UControlsSettingsWidget : public UUserWidget {
  GENERATED_BODY()

public:
  UPROPERTY(meta = (BindWidget))
  UScrollBox *KeyBindingsScrollBox;

  UPROPERTY(meta = (BindWidget))
  USlider *MouseSensitivityXSlider;

  UPROPERTY(meta = (BindWidget))
  USlider *MouseSensitivityYSlider;

  UPROPERTY(meta = (BindWidget))
  USlider *ControllerSensitivitySlider;

  UPROPERTY(meta = (BindWidget))
  USlider *SteeringWheelSensitivitySlider;

  UPROPERTY(meta = (BindWidget))
  UCheckBox *InvertYAxisCheckBox;

  UPROPERTY(meta = (BindWidget))
  UCheckBox *ToggleSprintCheckBox;

  UPROPERTY(meta = (BindWidget))
  UCheckBox *ToggleCrouchCheckBox;

  UPROPERTY(meta = (BindWidget))
  USlider *ControllerVibrationSlider;

protected:
  virtual void NativeConstruct() override;

private:
  UFUNCTION()
  void OnMouseSensitivityXChanged(float Value);

  UFUNCTION()
  void OnMouseSensitivityYChanged(float Value);

  UFUNCTION()
  void OnControllerSensitivityChanged(float Value);

  UFUNCTION()
  void OnSteeringWheelSensitivityChanged(float Value);

  UFUNCTION()
  void OnInvertYAxisChanged(bool bIsChecked);

  UFUNCTION()
  void OnToggleSprintChanged(bool bIsChecked);

  UFUNCTION()
  void OnToggleCrouchChanged(bool bIsChecked);

  UFUNCTION()
  void OnControllerVibrationChanged(float Value);
};
