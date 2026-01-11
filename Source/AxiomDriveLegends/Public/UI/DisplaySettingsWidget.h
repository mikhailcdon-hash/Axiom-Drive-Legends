#pragma once

// clang-format off
#include "Blueprint/UserWidget.h"
#include "Components/CheckBox.h"
#include "Components/ComboBoxString.h"
#include "Components/Slider.h"
#include "CoreMinimal.h"
#include "System/GameSettings.h"
#include "DisplaySettingsWidget.generated.h"
// clang-format on

/**
 * Display settings tab widget
 */
UCLASS()
class AXIOMDRIVELEGENDS_API UDisplaySettingsWidget : public UUserWidget {
  GENERATED_BODY()

public:
  UPROPERTY(meta = (BindWidget))
  UComboBoxString *ResolutionCombo;

  UPROPERTY(meta = (BindWidget))
  UComboBoxString *WindowModeCombo;

  UPROPERTY(meta = (BindWidget))
  UComboBoxString *GraphicsQualityCombo;

  UPROPERTY(meta = (BindWidget))
  UComboBoxString *FPSLimitCombo;

  UPROPERTY(meta = (BindWidget))
  UCheckBox *VSyncCheckBox;

  UPROPERTY(meta = (BindWidget))
  USlider *GammaSlider; // Brightness

  UPROPERTY(meta = (BindWidget))
  UComboBoxString *ColorblindModeCombo;

  UPROPERTY(meta = (BindWidget))
  UCheckBox *AIUpscalingCheckBox;

  UPROPERTY(meta = (BindWidget))
  UComboBoxString *SubtitleLanguageCombo;

protected:
  virtual void NativeConstruct() override;

private:
  UFUNCTION()
  void OnResolutionChanged(FString SelectedItem,
                           ESelectInfo::Type SelectionType);

  UFUNCTION()
  void OnWindowModeChanged(FString SelectedItem,
                           ESelectInfo::Type SelectionType);

  UFUNCTION()
  void OnGraphicsQualityChanged(FString SelectedItem,
                                ESelectInfo::Type SelectionType);

  UFUNCTION()
  void OnFPSLimitChanged(FString SelectedItem, ESelectInfo::Type SelectionType);

  UFUNCTION()
  void OnVSyncChanged(bool bIsChecked);

  UFUNCTION()
  void OnGammaChanged(float Value);

  UFUNCTION()
  void OnColorblindModeChanged(FString SelectedItem,
                               ESelectInfo::Type SelectionType);

  // Helper to populate combos
  void PopulateOptions();
};
