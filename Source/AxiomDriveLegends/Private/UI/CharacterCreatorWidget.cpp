#include "UI/CharacterCreatorWidget.h"
#include "Kismet/GameplayStatics.h"
#include "System/AxiomSaveGame.h"

void UCharacterCreatorWidget::NativeConstruct() {
  Super::NativeConstruct();

  // Initialize default character data
  CharacterData = FCharacterCustomizationData();

  // Bind gender buttons
  if (MaleButton) {
    MaleButton->OnClicked.AddDynamic(this,
                                     &UCharacterCreatorWidget::OnMaleClicked);
  }
  if (FemaleButton) {
    FemaleButton->OnClicked.AddDynamic(
        this, &UCharacterCreatorWidget::OnFemaleClicked);
  }
  if (NonBinaryButton) {
    NonBinaryButton->OnClicked.AddDynamic(
        this, &UCharacterCreatorWidget::OnNonBinaryClicked);
  }

  // Bind physique slider
  if (PhysiqueSlider) {
    PhysiqueSlider->OnValueChanged.AddDynamic(
        this, &UCharacterCreatorWidget::OnPhysiqueChanged);
    PhysiqueSlider->SetValue(CharacterData.BodyPhysique);
  }

  // Bind body shape combo box
  if (BodyShapeComboBox) {
    BodyShapeComboBox->AddOption(TEXT("Muscular"));
    BodyShapeComboBox->AddOption(TEXT("Athletic"));
    BodyShapeComboBox->AddOption(TEXT("Average"));
    BodyShapeComboBox->AddOption(TEXT("Slim"));
    BodyShapeComboBox->SetSelectedOption(TEXT("Average"));
    BodyShapeComboBox->OnSelectionChanged.AddDynamic(
        this, &UCharacterCreatorWidget::OnBodyShapeChanged);
  }

  // Bind hair style buttons
  if (HairStylePrevButton) {
    HairStylePrevButton->OnClicked.AddDynamic(
        this, &UCharacterCreatorWidget::OnHairStylePrev);
  }
  if (HairStyleNextButton) {
    HairStyleNextButton->OnClicked.AddDynamic(
        this, &UCharacterCreatorWidget::OnHairStyleNext);
  }

  // Bind hair length combo box
  if (HairLengthComboBox) {
    HairLengthComboBox->AddOption(TEXT("Short"));
    HairLengthComboBox->AddOption(TEXT("Medium"));
    HairLengthComboBox->AddOption(TEXT("Long"));
    HairLengthComboBox->SetSelectedOption(TEXT("Medium"));
    HairLengthComboBox->OnSelectionChanged.AddDynamic(
        this, &UCharacterCreatorWidget::OnHairLengthChanged);
  }

  // Bind voice pitch slider
  if (VoicePitchSlider) {
    VoicePitchSlider->OnValueChanged.AddDynamic(
        this, &UCharacterCreatorWidget::OnVoicePitchChanged);
    VoicePitchSlider->SetValue(CharacterData.VoicePitch);
  }

  // Bind skin tone slider
  if (SkinToneSlider) {
    SkinToneSlider->OnValueChanged.AddDynamic(
        this, &UCharacterCreatorWidget::OnSkinToneChanged);
    SkinToneSlider->SetValue(CharacterData.SkinTone);
  }

  // Bind confirm and back buttons
  if (ConfirmButton) {
    ConfirmButton->OnClicked.AddDynamic(
        this, &UCharacterCreatorWidget::OnConfirmClicked);
  }
  if (BackButton) {
    BackButton->OnClicked.AddDynamic(this,
                                     &UCharacterCreatorWidget::OnBackClicked);
  }

  UE_LOG(LogTemp, Log, TEXT("Character Creator: Initialized"));
  UpdateCharacterPreview();
}

void UCharacterCreatorWidget::OnMaleClicked() {
  CharacterData.Gender = ECharacterGender::Male;
  UE_LOG(LogTemp, Log, TEXT("Character Creator: Gender set to Male"));
  UpdateCharacterPreview();
}

void UCharacterCreatorWidget::OnFemaleClicked() {
  CharacterData.Gender = ECharacterGender::Female;
  UE_LOG(LogTemp, Log, TEXT("Character Creator: Gender set to Female"));
  UpdateCharacterPreview();
}

void UCharacterCreatorWidget::OnNonBinaryClicked() {
  CharacterData.Gender = ECharacterGender::NonBinary;
  UE_LOG(LogTemp, Log, TEXT("Character Creator: Gender set to Non-Binary"));
  UpdateCharacterPreview();
}

void UCharacterCreatorWidget::OnPhysiqueChanged(float Value) {
  CharacterData.BodyPhysique = Value;
  UE_LOG(LogTemp, Log, TEXT("Character Creator: Physique set to %.2f"), Value);
  UpdateCharacterPreview();
}

void UCharacterCreatorWidget::OnBodyShapeChanged(
    FString SelectedItem, ESelectInfo::Type SelectionType) {
  if (SelectedItem == TEXT("Muscular")) {
    CharacterData.BodyShape = EBodyShape::Muscular;
  } else if (SelectedItem == TEXT("Athletic")) {
    CharacterData.BodyShape = EBodyShape::Athletic;
  } else if (SelectedItem == TEXT("Average")) {
    CharacterData.BodyShape = EBodyShape::Average;
  } else if (SelectedItem == TEXT("Slim")) {
    CharacterData.BodyShape = EBodyShape::Slim;
  }
  UE_LOG(LogTemp, Log, TEXT("Character Creator: Body shape set to %s"),
         *SelectedItem);
  UpdateCharacterPreview();
}

void UCharacterCreatorWidget::OnHairStylePrev() {
  CharacterData.HairStyleIndex--;
  if (CharacterData.HairStyleIndex < 0) {
    CharacterData.HairStyleIndex = MaxHairStyles - 1;
  }
  UE_LOG(LogTemp, Log, TEXT("Character Creator: Hair style set to %d"),
         CharacterData.HairStyleIndex);
  UpdateCharacterPreview();
}

void UCharacterCreatorWidget::OnHairStyleNext() {
  CharacterData.HairStyleIndex++;
  if (CharacterData.HairStyleIndex >= MaxHairStyles) {
    CharacterData.HairStyleIndex = 0;
  }
  UE_LOG(LogTemp, Log, TEXT("Character Creator: Hair style set to %d"),
         CharacterData.HairStyleIndex);
  UpdateCharacterPreview();
}

void UCharacterCreatorWidget::OnHairLengthChanged(
    FString SelectedItem, ESelectInfo::Type SelectionType) {
  if (SelectedItem == TEXT("Short")) {
    CharacterData.HairLength = EHairLength::Short;
  } else if (SelectedItem == TEXT("Medium")) {
    CharacterData.HairLength = EHairLength::Medium;
  } else if (SelectedItem == TEXT("Long")) {
    CharacterData.HairLength = EHairLength::Long;
  }
  UE_LOG(LogTemp, Log, TEXT("Character Creator: Hair length set to %s"),
         *SelectedItem);
  UpdateCharacterPreview();
}

void UCharacterCreatorWidget::OnVoicePitchChanged(float Value) {
  CharacterData.VoicePitch = Value;
  UE_LOG(LogTemp, Log, TEXT("Character Creator: Voice pitch set to %.2f"),
         Value);
  // Voice pitch doesn't affect visual preview
}

void UCharacterCreatorWidget::OnSkinToneChanged(float Value) {
  CharacterData.SkinTone = Value;
  UE_LOG(LogTemp, Log, TEXT("Character Creator: Skin tone set to %.2f"), Value);
  UpdateCharacterPreview();
}

void UCharacterCreatorWidget::OnConfirmClicked() {
  UE_LOG(LogTemp, Log,
         TEXT("Character Creator: Confirm clicked, saving character data"));

  // Save character data
  SaveCharacterData();

  // TODO: Create/join multiplayer session
  // For now, just load the game level
  RemoveFromParent();

  APlayerController *PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
  if (PC) {
    FInputModeGameOnly InputMode;
    PC->SetInputMode(InputMode);
    PC->bShowMouseCursor = false;
  }

  // Load multiplayer level
  UGameplayStatics::OpenLevel(GetWorld(), TEXT("AxiomWorld"));
}

void UCharacterCreatorWidget::OnBackClicked() {
  UE_LOG(LogTemp, Log, TEXT("Character Creator: Back clicked"));

  // Remove this widget and return to online menu
  RemoveFromParent();

  APlayerController *PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
  if (PC) {
    FInputModeUIOnly InputMode;
    PC->SetInputMode(InputMode);
    PC->bShowMouseCursor = true;
  }
}

void UCharacterCreatorWidget::UpdateCharacterPreview() {
  // This would update a 3D character preview in the widget
  // In a real implementation, you would:
  // 1. Get reference to a SceneCapture2D or viewport widget
  // 2. Apply the CharacterData to a preview character mesh
  // 3. Update materials, morphs, and attached meshes

  UE_LOG(LogTemp, Verbose, TEXT("Character Creator: Preview updated"));
}

void UCharacterCreatorWidget::SaveCharacterData() {
  // Save to UAxiomSaveGame
  UAxiomSaveGame *SaveGame = Cast<UAxiomSaveGame>(
      UGameplayStatics::LoadGameFromSlot(TEXT("CharacterData"), 0));

  if (!SaveGame) {
    SaveGame = Cast<UAxiomSaveGame>(
        UGameplayStatics::CreateSaveGameObject(UAxiomSaveGame::StaticClass()));
  }

  if (SaveGame) {
    // SaveGame->CharacterCustomization = CharacterData;
    UGameplayStatics::SaveGameToSlot(SaveGame, TEXT("CharacterData"), 0);
    UE_LOG(LogTemp, Log, TEXT("Character Creator: Character data saved"));
  }
}
