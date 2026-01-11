#include "UI/ControlsSettingsWidget.h"

void UControlsSettingsWidget::NativeConstruct() {
  Super::NativeConstruct();

  // Bind Events
  if (MouseSensitivityXSlider)
    MouseSensitivityXSlider->OnValueChanged.AddDynamic(
        this, &UControlsSettingsWidget::OnMouseSensitivityXChanged);
  if (MouseSensitivityYSlider)
    MouseSensitivityYSlider->OnValueChanged.AddDynamic(
        this, &UControlsSettingsWidget::OnMouseSensitivityYChanged);
  if (ControllerSensitivitySlider)
    ControllerSensitivitySlider->OnValueChanged.AddDynamic(
        this, &UControlsSettingsWidget::OnControllerSensitivityChanged);
  if (SteeringWheelSensitivitySlider)
    SteeringWheelSensitivitySlider->OnValueChanged.AddDynamic(
        this, &UControlsSettingsWidget::OnSteeringWheelSensitivityChanged);
  if (InvertYAxisCheckBox)
    InvertYAxisCheckBox->OnCheckStateChanged.AddDynamic(
        this, &UControlsSettingsWidget::OnInvertYAxisChanged);
  if (ToggleSprintCheckBox)
    ToggleSprintCheckBox->OnCheckStateChanged.AddDynamic(
        this, &UControlsSettingsWidget::OnToggleSprintChanged);
  if (ToggleCrouchCheckBox)
    ToggleCrouchCheckBox->OnCheckStateChanged.AddDynamic(
        this, &UControlsSettingsWidget::OnToggleCrouchChanged);
  if (ControllerVibrationSlider)
    ControllerVibrationSlider->OnValueChanged.AddDynamic(
        this, &UControlsSettingsWidget::OnControllerVibrationChanged);
}

void UControlsSettingsWidget::OnMouseSensitivityXChanged(float Value) {
  UE_LOG(LogTemp, Log, TEXT("Mouse Sens X changed to: %.2f"), Value);
}

void UControlsSettingsWidget::OnMouseSensitivityYChanged(float Value) {
  UE_LOG(LogTemp, Log, TEXT("Mouse Sens Y changed to: %.2f"), Value);
}

void UControlsSettingsWidget::OnControllerSensitivityChanged(float Value) {
  UE_LOG(LogTemp, Log, TEXT("Controller Sens changed to: %.2f"), Value);
}

void UControlsSettingsWidget::OnSteeringWheelSensitivityChanged(float Value) {
  UE_LOG(LogTemp, Log, TEXT("Steering Wheel Sens changed to: %.2f"), Value);
}

void UControlsSettingsWidget::OnInvertYAxisChanged(bool bIsChecked) {
  UE_LOG(LogTemp, Log, TEXT("Invert Y Axis changed to: %s"),
         bIsChecked ? TEXT("On") : TEXT("Off"));
}

void UControlsSettingsWidget::OnToggleSprintChanged(bool bIsChecked) {
  UE_LOG(LogTemp, Log, TEXT("Toggle Sprint changed to: %s"),
         bIsChecked ? TEXT("On") : TEXT("Off"));
}

void UControlsSettingsWidget::OnToggleCrouchChanged(bool bIsChecked) {
  UE_LOG(LogTemp, Log, TEXT("Toggle Crouch changed to: %s"),
         bIsChecked ? TEXT("On") : TEXT("Off"));
}

void UControlsSettingsWidget::OnControllerVibrationChanged(float Value) {
  UE_LOG(LogTemp, Log, TEXT("Controller Vibration changed to: %.2f"), Value);
}
