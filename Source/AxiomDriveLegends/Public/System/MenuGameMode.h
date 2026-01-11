#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MenuGameMode.generated.h"

/**
 * Game mode specifically for menu levels
 * Displays loading screen on startup which transitions to main menu
 */
UCLASS()
class AXIOMDRIVELEGENDS_API AMenuGameMode : public AGameModeBase {
  GENERATED_BODY()

public:
  AMenuGameMode();

  /** Widget class for the loading screen */
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Menu")
  TSubclassOf<UUserWidget> LoadingScreenWidgetClass;

protected:
  virtual void BeginPlay() override;

private:
  /** Reference to the loading screen widget */
  UPROPERTY()
  UUserWidget *LoadingScreenWidget;
};
