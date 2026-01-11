#pragma once

#include "Blueprint/UserWidget.h"
#include "CoreMinimal.h"
#include "LoadingScreenWidget.generated.h"

/**
 * Loading screen widget that displays on game startup and transitions to main
 * menu
 */
UCLASS()
class AXIOMDRIVELEGENDS_API ULoadingScreenWidget : public UUserWidget {
  GENERATED_BODY()

public:
  /** Duration in seconds before transitioning to main menu */
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loading")
  float LoadingDuration = 3.0f;

  /** Widget class for the main menu to transition to */
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loading")
  TSubclassOf<UUserWidget> MainMenuWidgetClass;

protected:
  virtual void NativeConstruct() override;
  virtual void NativeTick(const FGeometry &MyGeometry,
                          float InDeltaTime) override;

private:
  /** Timer for tracking loading duration */
  float ElapsedTime = 0.0f;

  /** Flag to ensure we only transition once */
  bool bHasTransitioned = false;

  /** Transition to the main menu */
  void TransitionToMainMenu();
};
