#pragma once

// clang-format off
#include "Blueprint/UserWidget.h"
#include "Components/CheckBox.h"
#include "Components/ComboBoxString.h"
#include "Components/Slider.h"
#include "CoreMinimal.h"
#include "System/GameSettings.h"
#include "AudioSettingsWidget.generated.h"
// clang-format on

/**
 * Audio settings tab widget
 */
UCLASS()
class AXIOMDRIVELEGENDS_API UAudioSettingsWidget : public UUserWidget {
  GENERATED_BODY()

public:
  UPROPERTY(meta = (BindWidget))
  USlider *MasterVolumeSlider;

  UPROPERTY(meta = (BindWidget))
  USlider *MusicVolumeSlider;

  UPROPERTY(meta = (BindWidget))
  USlider *SFXVolumeSlider;

  UPROPERTY(meta = (BindWidget))
  USlider *VoiceChatVolumeSlider;

  UPROPERTY(meta = (BindWidget))
  USlider *DialogueVolumeSlider;

  UPROPERTY(meta = (BindWidget))
  UComboBoxString *OutputDeviceCombo;

  UPROPERTY(meta = (BindWidget))
  UCheckBox *MuteAllCheckBox;

protected:
  virtual void NativeConstruct() override;

private:
  UFUNCTION()
  void OnMasterVolumeChanged(float Value);

  UFUNCTION()
  void OnMusicVolumeChanged(float Value);

  UFUNCTION()
  void OnSFXVolumeChanged(float Value);

  UFUNCTION()
  void OnVoiceChatVolumeChanged(float Value);

  UFUNCTION()
  void OnDialogueVolumeChanged(float Value);

  UFUNCTION()
  void OnOutputDeviceChanged(FString SelectedItem,
                             ESelectInfo::Type SelectionType);

  UFUNCTION()
  void OnMuteAllChanged(bool bIsChecked);
};
