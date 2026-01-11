#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "AxiomMapsWidget.generated.h"

UCLASS()
class AXIOMDRIVELEGENDS_API UAxiomMapsWidget : public UUserWidget {
  GENERATED_BODY()

public:
  UFUNCTION(BlueprintCallable, Category = "Maps")
  void OnMapClicked(FVector2D ScreenPosition);

  UFUNCTION(BlueprintCallable, Category = "Maps")
  void SetDestination(FVector WorldLocation);

  UFUNCTION(BlueprintCallable, Category = "Maps")
  void ClearDestination();

  UPROPERTY(BlueprintReadOnly, Category = "Maps")
  FVector CurrentDestination;

  UPROPERTY(BlueprintReadOnly, Category = "Maps")
  bool bHasDestination = false;

protected:
  virtual void NativeConstruct() override;

private:
  FVector ScreenToWorldLocation(FVector2D ScreenPos);
};
