#include "UI/AudioSettingsWidget.h"

void UAudioSettingsWidget::NativeConstruct() {
  Super::NativeConstruct();

  // Populate Output Devices (Placeholder)
  if (OutputDeviceCombo) {
    OutputDeviceCombo->AddOption(TEXT("Default Output"));
    OutputDeviceCombo->AddOption(TEXT("Headphones"));
    OutputDeviceCombo->AddOption(TEXT("Speakers"));
    OutputDeviceCombo->SetSelectedOption(TEXT("Default Output"));
    OutputDeviceCombo->OnSelectionChanged.AddDynamic(
        this, &UAudioSettingsWidget::OnOutputDeviceChanged);
  }

  // Bind Events
  if (MasterVolumeSlider)
    MasterVolumeSlider->OnValueChanged.AddDynamic(
        this, &UAudioSettingsWidget::OnMasterVolumeChanged);
  if (MusicVolumeSlider)
    MusicVolumeSlider->OnValueChanged.AddDynamic(
        this, &UAudioSettingsWidget::OnMusicVolumeChanged);
  if (SFXVolumeSlider)
    SFXVolumeSlider->OnValueChanged.AddDynamic(
        this, &UAudioSettingsWidget::OnSFXVolumeChanged);
  if (VoiceChatVolumeSlider)
    VoiceChatVolumeSlider->OnValueChanged.AddDynamic(
        this, &UAudioSettingsWidget::OnVoiceChatVolumeChanged);
  if (DialogueVolumeSlider)
    DialogueVolumeSlider->OnValueChanged.AddDynamic(
        this, &UAudioSettingsWidget::OnDialogueVolumeChanged);
  if (MuteAllCheckBox)
    MuteAllCheckBox->OnCheckStateChanged.AddDynamic(
        this, &UAudioSettingsWidget::OnMuteAllChanged);
}

void UAudioSettingsWidget::OnMasterVolumeChanged(float Value) {
  UE_LOG(LogTemp, Log, TEXT("Master Volume changed to: %.2f"), Value);
}

void UAudioSettingsWidget::OnMusicVolumeChanged(float Value) {
  UE_LOG(LogTemp, Log, TEXT("Music Volume changed to: %.2f"), Value);
}

void UAudioSettingsWidget::OnSFXVolumeChanged(float Value) {
  UE_LOG(LogTemp, Log, TEXT("SFX Volume changed to: %.2f"), Value);
}

void UAudioSettingsWidget::OnVoiceChatVolumeChanged(float Value) {
  UE_LOG(LogTemp, Log, TEXT("Voice Chat Volume changed to: %.2f"), Value);
}

void UAudioSettingsWidget::OnDialogueVolumeChanged(float Value) {
  UE_LOG(LogTemp, Log, TEXT("Dialogue Volume changed to: %.2f"), Value);
}

void UAudioSettingsWidget::OnOutputDeviceChanged(
    FString SelectedItem, ESelectInfo::Type SelectionType) {
  UE_LOG(LogTemp, Log, TEXT("Output Device changed to: %s"), *SelectedItem);
}

void UAudioSettingsWidget::OnMuteAllChanged(bool bIsChecked) {
  UE_LOG(LogTemp, Log, TEXT("Mute All changed to: %s"),
         bIsChecked ? TEXT("Yes") : TEXT("No"));
}
