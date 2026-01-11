#pragma once

// clang-format off
#include "Blueprint/UserWidget.h"
#include "Characters/CharacterCustomizationData.h"
#include "Components/Button.h"
#include "Components/ComboBoxString.h"
#include "Components/Slider.h"
#include "CoreMinimal.h"
#include "CharacterCreatorWidget.generated.h"
// clang-format on

/**
 * Character customization widget
 * Allows players to customize their character appearance before joining
 * multiplayer
 */
UCLASS()
class AXIOMDRIVELEGENDS_API UCharacterCreatorWidget : public UUserWidget {
  GENERATED_BODY()

public:
  /** Current character customization data */
  UPROPERTY(BlueprintReadWrite, Category = "Character")
  FCharacterCustomizationData CharacterData;

  /** Gender selection: Male button */
  UPROPERTY(meta = (BindWidget))
  UButton *MaleButton;

  /** Gender selection: Female button */
  UPROPERTY(meta = (BindWidget))
  UButton *FemaleButton;

  /** Gender selection: Non-Binary button */
  UPROPERTY(meta = (BindWidget))
  UButton *NonBinaryButton;

  /** Body physique slider (0.0 = Slim, 1.0 = Muscular) */
  UPROPERTY(meta = (BindWidget))
  USlider *PhysiqueSlider;

  /** Body shape dropdown */
  UPROPERTY(meta = (BindWidget))
  UComboBoxString *BodyShapeComboBox;

  /** Hair style selector (previous/next buttons) */
  UPROPERTY(meta = (BindWidget))
  UButton *HairStylePrevButton;

  UPROPERTY(meta = (BindWidget))
  UButton *HairStyleNextButton;

  /** Hair length dropdown */
  UPROPERTY(meta = (BindWidget))
  UComboBoxString *HairLengthComboBox;

  /** Voice pitch slider (0.0 = Deep, 1.0 = High) */
  UPROPERTY(meta = (BindWidget))
  USlider *VoicePitchSlider;

  /** Skin tone slider (0.0 = Light, 1.0 = Dark) */
  UPROPERTY(meta = (BindWidget))
  USlider *SkinToneSlider;

  /** Confirm button */
  UPROPERTY(meta = (BindWidget))
  UButton *ConfirmButton;

  /** Back button */
  UPROPERTY(meta = (BindWidget))
  UButton *BackButton;

protected:
  virtual void NativeConstruct() override;

private:
  /** Called when Male button is clicked */
  UFUNCTION()
  void OnMaleClicked();

  /** Called when Female button is clicked */
  UFUNCTION()
  void OnFemaleClicked();

  /** Called when Non-Binary button is clicked */
  UFUNCTION()
  void OnNonBinaryClicked();

  /** Called when physique slider changes */
  UFUNCTION()
  void OnPhysiqueChanged(float Value);

  /** Called when body shape selection changes */
  UFUNCTION()
  void OnBodyShapeChanged(FString SelectedItem,
                          ESelectInfo::Type SelectionType);

  /** Called when hair style prev button is clicked */
  UFUNCTION()
  void OnHairStylePrev();

  /** Called when hair style next button is clicked */
  UFUNCTION()
  void OnHairStyleNext();

  /** Called when hair length selection changes */
  UFUNCTION()
  void OnHairLengthChanged(FString SelectedItem,
                           ESelectInfo::Type SelectionType);

  /** Called when voice pitch slider changes */
  UFUNCTION()
  void OnVoicePitchChanged(float Value);

  /** Called when skin tone slider changes */
  UFUNCTION()
  void OnSkinToneChanged(float Value);

  /** Called when Confirm button is clicked */
  UFUNCTION()
  void OnConfirmClicked();

  /** Called when Back button is clicked */
  UFUNCTION()
  void OnBackClicked();

  /** Update character preview based on current data */
  void UpdateCharacterPreview();

  /** Save character data to save game */
  void SaveCharacterData();

  /** Maximum number of hair styles available */
  static constexpr int32 MaxHairStyles = 10;
};
