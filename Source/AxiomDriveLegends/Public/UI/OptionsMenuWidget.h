#pragma once

// clang-format off
#include "Blueprint/UserWidget.h"
#include "Components/Button.h"
#include "Components/WidgetSwitcher.h"
#include "CoreMinimal.h"
#include "System/GameSettings.h"
#include "OptionsMenuWidget.generated.h"
// clang-format on

/**
 * Enhanced Options/Settings menu widget with tabbed categories
 */
UCLASS()
class AXIOMDRIVELEGENDS_API UOptionsMenuWidget : public UUserWidget {
  GENERATED_BODY()

public:
  // --- Tab Buttons ---
  UPROPERTY(meta = (BindWidget))
  UButton *DisplayTabButton;

  UPROPERTY(meta = (BindWidget))
  UButton *AudioTabButton;

  UPROPERTY(meta = (BindWidget))
  UButton *ControlsTabButton;

  UPROPERTY(meta = (BindWidget))
  UButton *InterfaceTabButton;

  // --- Content Switcher ---
  UPROPERTY(meta = (BindWidget))
  UWidgetSwitcher *SettingsSwitcher;

  // --- Global Buttons ---
  UPROPERTY(meta = (BindWidget))
  UButton *ApplyButton;

  UPROPERTY(meta = (BindWidget))
  UButton *ResetButton;

  UPROPERTY(meta = (BindWidget))
  UButton *BackButton;

  // --- Sub-Widgets (Bind these or create them dynamically) ---

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
  TSubclassOf<UUserWidget> DisplaySettingsClass;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
  TSubclassOf<UUserWidget> AudioSettingsClass;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
  TSubclassOf<UUserWidget> ControlsSettingsClass;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
  TSubclassOf<UUserWidget> InterfaceSettingsClass;

protected:
  virtual void NativeConstruct() override;

private:
  UFUNCTION()
  void OnDisplayTabClicked();

  UFUNCTION()
  void OnAudioTabClicked();

  UFUNCTION()
  void OnControlsTabClicked();

  UFUNCTION()
  void OnInterfaceTabClicked();

  UFUNCTION()
  void OnApplyClicked();

  UFUNCTION()
  void OnResetClicked();

  UFUNCTION()
  void OnBackClicked();

  void InitSubWidgets();
  void SaveSettings();

  // Helper to switch tabs
  void SetActiveTab(int32 Index);
};
