#include "UI/LoadingScreenWidget.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Kismet/GameplayStatics.h"

void ULoadingScreenWidget::NativeConstruct() {
  Super::NativeConstruct();

  ElapsedTime = 0.0f;
  bHasTransitioned = false;

  UE_LOG(LogTemp, Log,
         TEXT("Loading Screen: Initialized, will transition in %.1f seconds"),
         LoadingDuration);
}

void ULoadingScreenWidget::NativeTick(const FGeometry &MyGeometry,
                                      float InDeltaTime) {
  Super::NativeTick(MyGeometry, InDeltaTime);

  if (bHasTransitioned) {
    return;
  }

  ElapsedTime += InDeltaTime;

  // Check if loading duration has elapsed
  if (ElapsedTime >= LoadingDuration) {
    TransitionToMainMenu();
  }
}

void ULoadingScreenWidget::TransitionToMainMenu() {
  if (bHasTransitioned) {
    return;
  }

  bHasTransitioned = true;

  UE_LOG(LogTemp, Log, TEXT("Loading Screen: Transitioning to Main Menu"));

  // Remove this widget from viewport
  RemoveFromParent();

  // Create and display main menu widget
  if (MainMenuWidgetClass) {
    UUserWidget *MainMenuWidget =
        CreateWidget<UUserWidget>(GetWorld(), MainMenuWidgetClass);
    if (MainMenuWidget) {
      MainMenuWidget->AddToViewport();

      // Set input mode to UI only
      APlayerController *PC =
          UGameplayStatics::GetPlayerController(GetWorld(), 0);
      if (PC) {
        FInputModeUIOnly InputMode;
        InputMode.SetWidgetToFocus(MainMenuWidget->TakeWidget());
        PC->SetInputMode(InputMode);
        PC->bShowMouseCursor = true;
      }
    }
  } else {
    UE_LOG(LogTemp, Warning,
           TEXT("Loading Screen: MainMenuWidgetClass not set!"));
  }
}
