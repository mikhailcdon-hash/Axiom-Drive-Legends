#include "UI/AxiomSystemMenuWidget.h"
#include "Kismet/KismetSystemLibrary.h"

void UAxiomSystemMenuWidget::ToggleDLSS(bool bEnabled) {
  if (bEnabled) {
    // Mock DLSS Enable
    UE_LOG(LogTemp, Log,
           TEXT("SystemSettings: DLSS 4.5 Enabled. Frame Gen Active."));
    // GEngine->Exec(GetWorld(), TEXT("r.NGX.DLSS.Enable 1"));
  } else {
    UE_LOG(LogTemp, Log, TEXT("SystemSettings: DLSS Disabled."));
    // GEngine->Exec(GetWorld(), TEXT("r.NGX.DLSS.Enable 0"));
  }
}

void UAxiomSystemMenuWidget::SetAudioVolume(float Volume) {
  UE_LOG(LogTemp, Log, TEXT("SystemSettings: Master Volume set to %f"), Volume);
  // UGameplayStatics::SetSoundMixClassOverride...
}

void UAxiomSystemMenuWidget::OpenMap() {
  bIsMapOpen = true;
  UE_LOG(LogTemp, Log, TEXT("UI: Vector Map Opened."));
}

void UAxiomSystemMenuWidget::CloseMap() {
  bIsMapOpen = false;
  UE_LOG(LogTemp, Log, TEXT("UI: Vector Map Closed."));
}

void UAxiomSystemMenuWidget::RefreshInventoryDisplay() {
  UE_LOG(LogTemp, Log, TEXT("UI: Refreshing Inventory Grid..."));
}
