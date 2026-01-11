#include "UI/OnlineMenuWidget.h"
#include "Kismet/GameplayStatics.h"

void UOnlineMenuWidget::NativeConstruct() {
  Super::NativeConstruct();

  // Bind button click events
  if (HostButton) {
    HostButton->OnClicked.AddDynamic(this, &UOnlineMenuWidget::OnHostClicked);
  } else {
    UE_LOG(LogTemp, Warning,
           TEXT("Online Menu: HostButton not bound in Blueprint!"));
  }

  if (JoinButton) {
    JoinButton->OnClicked.AddDynamic(this, &UOnlineMenuWidget::OnJoinClicked);
  } else {
    UE_LOG(LogTemp, Warning,
           TEXT("Online Menu: JoinButton not bound in Blueprint!"));
  }

  if (BackButton) {
    BackButton->OnClicked.AddDynamic(this, &UOnlineMenuWidget::OnBackClicked);
  } else {
    UE_LOG(LogTemp, Warning,
           TEXT("Online Menu: BackButton not bound in Blueprint!"));
  }

  UE_LOG(LogTemp, Log, TEXT("Online Menu: Initialized"));
}

void UOnlineMenuWidget::OnHostClicked() {
  UE_LOG(LogTemp, Log,
         TEXT("Online Menu: Host button clicked, opening character creator"));

  // Create and display character creator widget
  if (CharacterCreatorWidgetClass) {
    if (!CharacterCreatorWidget) {
      CharacterCreatorWidget =
          CreateWidget<UUserWidget>(GetWorld(), CharacterCreatorWidgetClass);
      if (CharacterCreatorWidget) {
        // Hide this menu
        SetVisibility(ESlateVisibility::Hidden);

        // Show character creator
        CharacterCreatorWidget->AddToViewport(2); // Higher Z-order

        // Keep input mode on UI
        APlayerController *PC =
            UGameplayStatics::GetPlayerController(GetWorld(), 0);
        if (PC) {
          FInputModeUIOnly InputMode;
          InputMode.SetWidgetToFocus(CharacterCreatorWidget->TakeWidget());
          PC->SetInputMode(InputMode);
          PC->bShowMouseCursor = true;
        }
      }
    } else {
      SetVisibility(ESlateVisibility::Hidden);
      CharacterCreatorWidget->SetVisibility(ESlateVisibility::Visible);
    }
  } else {
    UE_LOG(LogTemp, Warning,
           TEXT("Online Menu: CharacterCreatorWidgetClass not set!"));
  }
}

void UOnlineMenuWidget::OnJoinClicked() {
  UE_LOG(LogTemp, Log,
         TEXT("Online Menu: Join button clicked, opening session browser"));

  // Create and display session browser widget
  if (SessionBrowserWidgetClass) {
    if (!SessionBrowserWidget) {
      SessionBrowserWidget =
          CreateWidget<UUserWidget>(GetWorld(), SessionBrowserWidgetClass);
      if (SessionBrowserWidget) {
        SessionBrowserWidget->AddToViewport(2); // Higher Z-order

        // Keep input mode on UI
        APlayerController *PC =
            UGameplayStatics::GetPlayerController(GetWorld(), 0);
        if (PC) {
          FInputModeUIOnly InputMode;
          InputMode.SetWidgetToFocus(SessionBrowserWidget->TakeWidget());
          PC->SetInputMode(InputMode);
          PC->bShowMouseCursor = true;
        }
      }
    } else {
      SessionBrowserWidget->AddToViewport(2);
    }
  } else {
    UE_LOG(LogTemp, Warning,
           TEXT("Online Menu: SessionBrowserWidgetClass not set!"));
  }
}

void UOnlineMenuWidget::OnBackClicked() {
  UE_LOG(LogTemp, Log, TEXT("Online Menu: Back button clicked"));

  // Remove this widget from viewport
  RemoveFromParent();

  // Return focus to main menu
  APlayerController *PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
  if (PC) {
    FInputModeUIOnly InputMode;
    PC->SetInputMode(InputMode);
    PC->bShowMouseCursor = true;
  }
}
