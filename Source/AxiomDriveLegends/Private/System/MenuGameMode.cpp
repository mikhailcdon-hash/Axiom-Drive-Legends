#include "System/MenuGameMode.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"

AMenuGameMode::AMenuGameMode() {
  // Set default pawn class to none (we don't need a pawn in menus)
  DefaultPawnClass = nullptr;
}

void AMenuGameMode::BeginPlay() {
  Super::BeginPlay();

  UE_LOG(LogTemp, Log, TEXT("Menu Game Mode: Starting"));

  // Get player controller
  APlayerController *PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
  if (!PC) {
    UE_LOG(LogTemp, Error, TEXT("Menu Game Mode: No player controller found!"));
    return;
  }

  // Set input mode to UI only
  FInputModeUIOnly InputMode;
  PC->SetInputMode(InputMode);
  PC->bShowMouseCursor = true;

  // Create and display loading screen widget
  if (LoadingScreenWidgetClass) {
    LoadingScreenWidget =
        CreateWidget<UUserWidget>(GetWorld(), LoadingScreenWidgetClass);
    if (LoadingScreenWidget) {
      LoadingScreenWidget->AddToViewport();

      // Set widget to focus
      InputMode.SetWidgetToFocus(LoadingScreenWidget->TakeWidget());
      PC->SetInputMode(InputMode);

      UE_LOG(LogTemp, Log, TEXT("Menu Game Mode: Loading screen displayed"));
    } else {
      UE_LOG(LogTemp, Error,
             TEXT("Menu Game Mode: Failed to create loading screen widget!"));
    }
  } else {
    UE_LOG(LogTemp, Warning,
           TEXT("Menu Game Mode: LoadingScreenWidgetClass not set!"));
  }
}
