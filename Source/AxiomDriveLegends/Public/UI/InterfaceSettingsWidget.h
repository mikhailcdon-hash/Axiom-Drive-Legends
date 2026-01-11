#pragma once

// clang-format off
#include "Blueprint/UserWidget.h"
#include "Components/CheckBox.h"
#include "Components/ComboBoxString.h"
#include "Components/Slider.h"
#include "CoreMinimal.h"
#include "System/GameSettings.h"
#include "InterfaceSettingsWidget.generated.h"
// clang-format on

/**
 * Interface settings tab widget
 */
UCLASS()
class AXIOMDRIVELEGENDS_API UInterfaceSettingsWidget : public UUserWidget {
  GENERATED_BODY()

public:
  UPROPERTY(meta = (BindWidget))
  UCheckBox *ShowMiniMapCheckBox;

  UPROPERTY(meta = (BindWidget))
  UCheckBox *ShowFPSCounterCheckBox;

  UPROPERTY(meta = (BindWidget))
  UCheckBox *ShowQuestTrackerCheckBox;

  UPROPERTY(meta = (BindWidget))
  UCheckBox *ShowCrosshairCheckBox;

  UPROPERTY(meta = (BindWidget))
  USlider *HUDOpacitySlider;

  UPROPERTY(meta = (BindWidget))
  UComboBoxString *SubtitleSizeCombo;

  UPROPERTY(meta = (BindWidget))
  UCheckBox *ShowSpeakerNamesCheckBox;

  UPROPERTY(meta = (BindWidget))
  USlider *MiniMapSizeSlider;

  UPROPERTY(meta = (BindWidget))
  USlider *MiniMapOpacitySlider;

protected:
  virtual void NativeConstruct() override;

private:
  UFUNCTION()
  void OnShowMiniMapChanged(bool bIsChecked);

  UFUNCTION()
  void OnShowFPSCounterChanged(bool bIsChecked);

  UFUNCTION()
  void OnShowQuestTrackerChanged(bool bIsChecked);

  UFUNCTION()
  void OnShowCrosshairChanged(bool bIsChecked);

  UFUNCTION()
  void OnHUDOpacityChanged(float Value);

  UFUNCTION()
  void OnSubtitleSizeChanged(FString SelectedItem,
                             ESelectInfo::Type SelectionType);

  UFUNCTION()
  void OnShowSpeakerNamesChanged(bool bIsChecked);

  UFUNCTION()
  void OnMiniMapSizeChanged(float Value);

  UFUNCTION()
  void OnMiniMapOpacityChanged(float Value);
};
