#include "UI/MetaHumanCustomizerWidget.h"
#include "Characters/AxiomCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "System/AxiomSaveGame.h"

void UMetaHumanCustomizerWidget::OnHeightChanged(float NewHeight) {
  CurrentHeight = NewHeight;
  if (AAxiomCharacter *Character = GetPlayerCharacter()) {
    Character->UpdateBodyProportions(CurrentHeight, CurrentWeight,
                                     CurrentMuscle);
  }
}

void UMetaHumanCustomizerWidget::OnWeightChanged(float NewWeight) {
  CurrentWeight = NewWeight;
  if (AAxiomCharacter *Character = GetPlayerCharacter()) {
    Character->UpdateBodyProportions(CurrentHeight, CurrentWeight,
                                     CurrentMuscle);
  }
}

void UMetaHumanCustomizerWidget::OnMuscleChanged(float NewMuscle) {
  CurrentMuscle = NewMuscle;
  if (AAxiomCharacter *Character = GetPlayerCharacter()) {
    Character->UpdateBodyProportions(CurrentHeight, CurrentWeight,
                                     CurrentMuscle);
  }
}

void UMetaHumanCustomizerWidget::FinalizeCharacter() {
  // Generate DNA string (Simplified for mock implementation)
  FString DNA = FString::Printf(TEXT("H:%.2f|W:%.2f|M:%.2f"), CurrentHeight,
                                CurrentWeight, CurrentMuscle);

  // Save to file
  if (UAxiomSaveGame *SaveObj =
          Cast<UAxiomSaveGame>(UGameplayStatics::CreateSaveGameObject(
              UAxiomSaveGame::StaticClass()))) {
    SaveObj->BodyDNAString = DNA;
    UGameplayStatics::SaveGameToSlot(SaveObj, TEXT("AxiomPlayerSlot"), 0);
  }

  // Initiate transition to safehouse level
  UGameplayStatics::OpenLevel(GetWorld(), TEXT("L_DocksSafehouse"));
}

AAxiomCharacter *UMetaHumanCustomizerWidget::GetPlayerCharacter() const {
  return Cast<AAxiomCharacter>(
      UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
}
