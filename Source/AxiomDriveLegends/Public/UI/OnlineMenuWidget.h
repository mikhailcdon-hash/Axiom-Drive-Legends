#pragma once

#include "Blueprint/UserWidget.h"
#include "Components/Button.h"
#include "CoreMinimal.h"
#include "OnlineMenuWidget.generated.h"

/**
 * Online multiplayer menu widget
 * Allows players to host or join multiplayer sessions
 */
UCLASS()
class AXIOMDRIVELEGENDS_API UOnlineMenuWidget : public UUserWidget {
  GENERATED_BODY()

public:
  /** Widget class for the character creator */
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Online")
  TSubclassOf<UUserWidget> CharacterCreatorWidgetClass;

  /** Widget class for the session browser */
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Online")
  TSubclassOf<UUserWidget> SessionBrowserWidgetClass;

  /** Host Game button - bind this in Blueprint */
  UPROPERTY(meta = (BindWidget))
  UButton *HostButton;

  /** Join Game button - bind this in Blueprint */
  UPROPERTY(meta = (BindWidget))
  UButton *JoinButton;

  /** Back button - bind this in Blueprint */
  UPROPERTY(meta = (BindWidget))
  UButton *BackButton;

protected:
  virtual void NativeConstruct() override;

private:
  /** Called when Host button is clicked */
  UFUNCTION()
  void OnHostClicked();

  /** Called when Join button is clicked */
  UFUNCTION()
  void OnJoinClicked();

  /** Called when Back button is clicked */
  UFUNCTION()
  void OnBackClicked();

  /** Reference to character creator widget if open */
  UPROPERTY()
  UUserWidget *CharacterCreatorWidget;

  /** Reference to session browser widget if open */
  UPROPERTY()
  UUserWidget *SessionBrowserWidget;
};
