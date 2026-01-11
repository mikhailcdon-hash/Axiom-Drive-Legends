#include "UI/InterfaceSettingsWidget.h"
#include "Kismet/KismetSystemLibrary.h"

void UInterfaceSettingsWidget::NativeConstruct() {
  Super::NativeConstruct();

  // Populate Subtitle Size
  if (SubtitleSizeCombo) {
    SubtitleSizeCombo->AddOption(TEXT("Small"));
    SubtitleSizeCombo->AddOption(TEXT("Medium"));
    SubtitleSizeCombo->AddOption(TEXT("Large"));
    SubtitleSizeCombo->SetSelectedOption(TEXT("Medium"));
  }

  // Bind Events
  if (ShowMiniMapCheckBox)
    ShowMiniMapCheckBox->OnCheckStateChanged.AddDynamic(
        this, &UInterfaceSettingsWidget::OnShowMiniMapChanged);
  if (ShowFPSCounterCheckBox)
    ShowFPSCounterCheckBox->OnCheckStateChanged.AddDynamic(
        this, &UInterfaceSettingsWidget::OnShowFPSCounterChanged);
  if (ShowQuestTrackerCheckBox)
    ShowQuestTrackerCheckBox->OnCheckStateChanged.AddDynamic(
        this, &UInterfaceSettingsWidget::OnShowQuestTrackerChanged);
  if (ShowCrosshairCheckBox)
    ShowCrosshairCheckBox->OnCheckStateChanged.AddDynamic(
        this, &UInterfaceSettingsWidget::OnShowCrosshairChanged);
  if (HUDOpacitySlider)
    HUDOpacitySlider->OnValueChanged.AddDynamic(
        this, &UInterfaceSettingsWidget::OnHUDOpacityChanged);
  if (SubtitleSizeCombo)
    SubtitleSizeCombo->OnSelectionChanged.AddDynamic(
        this, &UInterfaceSettingsWidget::OnSubtitleSizeChanged);
  if (ShowSpeakerNamesCheckBox)
    ShowSpeakerNamesCheckBox->OnCheckStateChanged.AddDynamic(
        this, &UInterfaceSettingsWidget::OnShowSpeakerNamesChanged);
  if (MiniMapSizeSlider)
    MiniMapSizeSlider->OnValueChanged.AddDynamic(
        this, &UInterfaceSettingsWidget::OnMiniMapSizeChanged);
  if (MiniMapOpacitySlider)
    MiniMapOpacitySlider->OnValueChanged.AddDynamic(
        this, &UInterfaceSettingsWidget::OnMiniMapOpacityChanged);
}

void UInterfaceSettingsWidget::OnShowMiniMapChanged(bool bIsChecked) {
  UE_LOG(LogTemp, Log, TEXT("Show Mini-Map changed to: %s"),
         bIsChecked ? TEXT("Yes") : TEXT("No"));
}

void UInterfaceSettingsWidget::OnShowFPSCounterChanged(bool bIsChecked) {
  UE_LOG(LogTemp, Log, TEXT("Show FPS Counter changed to: %s"),
         bIsChecked ? TEXT("Yes") : TEXT("No"));

  // Example implementation
  if (UKismetSystemLibrary::IsDedicatedServer(GetWorld()))
    return;

  APlayerController *PC = GetOwningPlayer();
  if (PC) {
    if (bIsChecked) {
      PC->ConsoleCommand(TEXT("stat fps"));
    } else {
      PC->ConsoleCommand(TEXT(
          "stat fps")); // Toggles, might want separate enable/disable logic
    }
  }
}

void UInterfaceSettingsWidget::OnShowQuestTrackerChanged(bool bIsChecked) {
  UE_LOG(LogTemp, Log, TEXT("Show Quest Tracker changed to: %s"),
         bIsChecked ? TEXT("Yes") : TEXT("No"));
}

void UInterfaceSettingsWidget::OnShowCrosshairChanged(bool bIsChecked) {
  UE_LOG(LogTemp, Log, TEXT("Show Crosshair changed to: %s"),
         bIsChecked ? TEXT("Yes") : TEXT("No"));
}

void UInterfaceSettingsWidget::OnHUDOpacityChanged(float Value) {
  UE_LOG(LogTemp, Log, TEXT("HUD Opacity changed to: %.2f"), Value);
}

void UInterfaceSettingsWidget::OnSubtitleSizeChanged(
    FString SelectedItem, ESelectInfo::Type SelectionType) {
  UE_LOG(LogTemp, Log, TEXT("Subtitle Size changed to: %s"), *SelectedItem);
}

void UInterfaceSettingsWidget::OnShowSpeakerNamesChanged(bool bIsChecked) {
  UE_LOG(LogTemp, Log, TEXT("Show Speaker Names changed to: %s"),
         bIsChecked ? TEXT("Yes") : TEXT("No"));
}

void UInterfaceSettingsWidget::OnMiniMapSizeChanged(float Value) {
  UE_LOG(LogTemp, Log, TEXT("Mini-Map Size changed to: %.2f"), Value);
}

void UInterfaceSettingsWidget::OnMiniMapOpacityChanged(float Value) {
  UE_LOG(LogTemp, Log, TEXT("Mini-Map Opacity changed to: %.2f"), Value);
}
