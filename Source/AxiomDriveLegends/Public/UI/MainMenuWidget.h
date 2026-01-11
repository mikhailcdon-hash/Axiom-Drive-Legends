#pragma once

#include "Blueprint/UserWidget.h"
#include "Components/Button.h"
#include "CoreMinimal.h"
#include "MainMenuWidget.generated.h"

/**
 * Main menu widget with Play, Options, and Quit buttons
 */
UCLASS()
class AXIOMDRIVELEGENDS_API UMainMenuWidget : public UUserWidget {
  GENERATED_BODY()

public:
  /** Name of the level to load when Play is clicked */
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Menu")
  FName GameLevelName = TEXT("AxiomWorld");

  /** Widget class for the options menu */
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Menu")
  TSubclassOf<UUserWidget> OptionsMenuWidgetClass;

  /** Widget class for the online menu */
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Menu")
  TSubclassOf<UUserWidget> OnlineMenuWidgetClass;

  /** Play button - bind this in Blueprint */
  UPROPERTY(meta = (BindWidget))
  UButton *PlayButton;

  /** Options button - bind this in Blueprint */
  UPROPERTY(meta = (BindWidget))
  UButton *OptionsButton;

  /** Quit button - bind this in Blueprint */
  UPROPERTY(meta = (BindWidget))
  UButton *QuitButton;

  /** Online button - bind this in Blueprint */
  UPROPERTY(meta = (BindWidget))
  UButton *OnlineButton;

protected:
  virtual void NativeConstruct() override;

private:
  /** Called when Play button is clicked */
  UFUNCTION()
  void OnPlayClicked();

  /** Called when Options button is clicked */
  UFUNCTION()
  void OnOptionsClicked();

  /** Called when Quit button is clicked */
  UFUNCTION()
  void OnQuitClicked();

  /** Called when Online button is clicked */
  UFUNCTION()
  void OnOnlineClicked();

  /** Reference to the options menu widget if open */
  UPROPERTY()
  UUserWidget *OptionsMenuWidget;

  /** Reference to the online menu widget if open */
  UPROPERTY()
  UUserWidget *OnlineMenuWidget;
};
