#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "AxiomSystemMenuWidget.generated.h"

UCLASS()
class AXIOMDRIVELEGENDS_API UAxiomSystemMenuWidget : public UUserWidget {
  GENERATED_BODY()

public:
  // --- SETTINGS ---
  UFUNCTION(BlueprintCallable, Category = "Settings")
  void ToggleDLSS(bool bEnabled);

  UFUNCTION(BlueprintCallable, Category = "Settings")
  void SetAudioVolume(float Volume);

  // --- MAP ---
  UFUNCTION(BlueprintCallable, Category = "Map")
  void OpenMap();

  UFUNCTION(BlueprintCallable, Category = "Map")
  void CloseMap();

  UPROPERTY(BlueprintReadOnly, Category = "UI State")
  bool bIsMapOpen = false;

  // --- INVENTORY ---
  UFUNCTION(BlueprintCallable, Category = "Inventory")
  void RefreshInventoryDisplay();
};
