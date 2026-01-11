#include "UI/DisplaySettingsWidget.h"
#include "GameFramework/GameUserSettings.h"

void UDisplaySettingsWidget::NativeConstruct() {
  Super::NativeConstruct();

  PopulateOptions();

  // Bind Events
  if (ResolutionCombo)
    ResolutionCombo->OnSelectionChanged.AddDynamic(
        this, &UDisplaySettingsWidget::OnResolutionChanged);
  if (WindowModeCombo)
    WindowModeCombo->OnSelectionChanged.AddDynamic(
        this, &UDisplaySettingsWidget::OnWindowModeChanged);
  if (GraphicsQualityCombo)
    GraphicsQualityCombo->OnSelectionChanged.AddDynamic(
        this, &UDisplaySettingsWidget::OnGraphicsQualityChanged);
  if (FPSLimitCombo)
    FPSLimitCombo->OnSelectionChanged.AddDynamic(
        this, &UDisplaySettingsWidget::OnFPSLimitChanged);
  if (VSyncCheckBox)
    VSyncCheckBox->OnCheckStateChanged.AddDynamic(
        this, &UDisplaySettingsWidget::OnVSyncChanged);
  if (GammaSlider)
    GammaSlider->OnValueChanged.AddDynamic(
        this, &UDisplaySettingsWidget::OnGammaChanged);
  if (ColorblindModeCombo)
    ColorblindModeCombo->OnSelectionChanged.AddDynamic(
        this, &UDisplaySettingsWidget::OnColorblindModeChanged);

  // Load current settings (placeholders for now, normally would load from
  // Saved/Config)
}

void UDisplaySettingsWidget::PopulateOptions() {
  if (ResolutionCombo) {
    ResolutionCombo->AddOption(TEXT("1920x1080"));
    ResolutionCombo->AddOption(TEXT("2560x1440"));
    ResolutionCombo->AddOption(TEXT("3840x2160"));
    ResolutionCombo->SetSelectedOption(TEXT("1920x1080"));
  }

  if (WindowModeCombo) {
    WindowModeCombo->AddOption(TEXT("Fullscreen"));
    WindowModeCombo->AddOption(TEXT("Windowed Fullscreen"));
    WindowModeCombo->AddOption(TEXT("Windowed"));
    WindowModeCombo->SetSelectedOption(TEXT("Windowed Fullscreen"));
  }

  if (GraphicsQualityCombo) {
    GraphicsQualityCombo->AddOption(TEXT("Low"));
    GraphicsQualityCombo->AddOption(TEXT("Medium"));
    GraphicsQualityCombo->AddOption(TEXT("High"));
    GraphicsQualityCombo->AddOption(TEXT("Ultra"));
    GraphicsQualityCombo->SetSelectedOption(TEXT("High"));
  }

  if (FPSLimitCombo) {
    FPSLimitCombo->AddOption(TEXT("30"));
    FPSLimitCombo->AddOption(TEXT("60"));
    FPSLimitCombo->AddOption(TEXT("120"));
    FPSLimitCombo->AddOption(TEXT("144"));
    FPSLimitCombo->AddOption(TEXT("Unlimited"));
    FPSLimitCombo->SetSelectedOption(TEXT("Unlimited"));
  }

  if (ColorblindModeCombo) {
    ColorblindModeCombo->AddOption(TEXT("None"));
    ColorblindModeCombo->AddOption(TEXT("Protanopia"));
    ColorblindModeCombo->AddOption(TEXT("Deuteranopia"));
    ColorblindModeCombo->AddOption(TEXT("Tritanopia"));
    ColorblindModeCombo->SetSelectedOption(TEXT("None"));
  }

  if (SubtitleLanguageCombo) {
    SubtitleLanguageCombo->AddOption(TEXT("English"));
    SubtitleLanguageCombo->AddOption(TEXT("Spanish"));
    SubtitleLanguageCombo->AddOption(TEXT("French"));
    SubtitleLanguageCombo->SetSelectedOption(TEXT("English"));
  }
}

void UDisplaySettingsWidget::OnResolutionChanged(
    FString SelectedItem, ESelectInfo::Type SelectionType) {
  // Logic to parse string and apply resolution
  UE_LOG(LogTemp, Log, TEXT("Resolution changed to: %s"), *SelectedItem);
}

void UDisplaySettingsWidget::OnWindowModeChanged(
    FString SelectedItem, ESelectInfo::Type SelectionType) {
  UE_LOG(LogTemp, Log, TEXT("Window Mode changed to: %s"), *SelectedItem);
}

void UDisplaySettingsWidget::OnGraphicsQualityChanged(
    FString SelectedItem, ESelectInfo::Type SelectionType) {
  UE_LOG(LogTemp, Log, TEXT("Graphics Quality changed to: %s"), *SelectedItem);
}

void UDisplaySettingsWidget::OnFPSLimitChanged(
    FString SelectedItem, ESelectInfo::Type SelectionType) {
  UE_LOG(LogTemp, Log, TEXT("FPS Limit changed to: %s"), *SelectedItem);
}

void UDisplaySettingsWidget::OnVSyncChanged(bool bIsChecked) {
  UE_LOG(LogTemp, Log, TEXT("VSync changed to: %s"),
         bIsChecked ? TEXT("On") : TEXT("Off"));
}

void UDisplaySettingsWidget::OnGammaChanged(float Value) {
  // Logic to adjust gamma
}

void UDisplaySettingsWidget::OnColorblindModeChanged(
    FString SelectedItem, ESelectInfo::Type SelectionType) {
  // Logic to apply colorblind post-process
  UE_LOG(LogTemp, Log, TEXT("Colorblind Mode changed to: %s"), *SelectedItem);
}
