#include "UI/MainMenuWidget.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

void UMainMenuWidget::NativeConstruct() {
  Super::NativeConstruct();

  // Bind button click events
  if (PlayButton) {
    PlayButton->OnClicked.AddDynamic(this, &UMainMenuWidget::OnPlayClicked);
  } else {
    UE_LOG(LogTemp, Warning,
           TEXT("Main Menu: PlayButton not bound in Blueprint!"));
  }

  if (OptionsButton) {
    OptionsButton->OnClicked.AddDynamic(this,
                                        &UMainMenuWidget::OnOptionsClicked);
  } else {
    UE_LOG(LogTemp, Warning,
           TEXT("Main Menu: OptionsButton not bound in Blueprint!"));
  }

  if (QuitButton) {
    QuitButton->OnClicked.AddDynamic(this, &UMainMenuWidget::OnQuitClicked);
  } else {
    UE_LOG(LogTemp, Warning,
           TEXT("Main Menu: QuitButton not bound in Blueprint!"));
  }

  if (OnlineButton) {
    OnlineButton->OnClicked.AddDynamic(this, &UMainMenuWidget::OnOnlineClicked);
  } else {
    UE_LOG(LogTemp, Warning,
           TEXT("Main Menu: OnlineButton not bound in Blueprint!"));
  }

  UE_LOG(LogTemp, Log, TEXT("Main Menu: Initialized"));
}

void UMainMenuWidget::OnPlayClicked() {
  UE_LOG(LogTemp, Log,
         TEXT("Main Menu: Play button clicked, loading level: %s"),
         *GameLevelName.ToString());

  // Remove this widget from viewport
  RemoveFromParent();

  // Set input mode back to game
  APlayerController *PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
  if (PC) {
    FInputModeGameOnly InputMode;
    PC->SetInputMode(InputMode);
    PC->bShowMouseCursor = false;
  }

  // Load the game level
  UGameplayStatics::OpenLevel(GetWorld(), GameLevelName);
}

void UMainMenuWidget::OnOptionsClicked() {
  UE_LOG(LogTemp, Log, TEXT("Main Menu: Options button clicked"));

  // Create and display options menu widget
  if (OptionsMenuWidgetClass) {
    if (!OptionsMenuWidget) {
      OptionsMenuWidget =
          CreateWidget<UUserWidget>(GetWorld(), OptionsMenuWidgetClass);
      if (OptionsMenuWidget) {
        OptionsMenuWidget->AddToViewport(1); // Higher Z-order than main menu

        // Keep input mode on UI
        APlayerController *PC =
            UGameplayStatics::GetPlayerController(GetWorld(), 0);
        if (PC) {
          FInputModeUIOnly InputMode;
          InputMode.SetWidgetToFocus(OptionsMenuWidget->TakeWidget());
          PC->SetInputMode(InputMode);
          PC->bShowMouseCursor = true;
        }
      }
    } else {
      // Options menu already open, just bring it to front
      OptionsMenuWidget->AddToViewport(1);
    }
  } else {
    UE_LOG(LogTemp, Warning,
           TEXT("Main Menu: OptionsMenuWidgetClass not set!"));
  }
}

void UMainMenuWidget::OnOnlineClicked() {
  UE_LOG(LogTemp, Log, TEXT("Main Menu: Online button clicked"));

  // Create and display online menu widget
  if (OnlineMenuWidgetClass) {
    if (!OnlineMenuWidget) {
      OnlineMenuWidget =
          CreateWidget<UUserWidget>(GetWorld(), OnlineMenuWidgetClass);
      if (OnlineMenuWidget) {
        OnlineMenuWidget->AddToViewport(1); // Higher Z-order than main menu

        // Keep input mode on UI
        APlayerController *PC =
            UGameplayStatics::GetPlayerController(GetWorld(), 0);
        if (PC) {
          FInputModeUIOnly InputMode;
          InputMode.SetWidgetToFocus(OnlineMenuWidget->TakeWidget());
          PC->SetInputMode(InputMode);
          PC->bShowMouseCursor = true;
        }
      }
    } else {
      // Online menu already open, just bring it to front
      OnlineMenuWidget->AddToViewport(1);
    }
  } else {
    UE_LOG(LogTemp, Warning, TEXT("Main Menu: OnlineMenuWidgetClass not set!"));
  }
}

void UMainMenuWidget::OnQuitClicked() {
  UE_LOG(LogTemp, Log, TEXT("Main Menu: Quit button clicked, exiting game"));

  APlayerController *PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
  if (PC) {
    UKismetSystemLibrary::QuitGame(GetWorld(), PC, EQuitPreference::Quit,
                                   false);
  }
}
