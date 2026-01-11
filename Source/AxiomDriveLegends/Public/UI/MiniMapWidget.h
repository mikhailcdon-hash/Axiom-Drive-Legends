#pragma once

#include "Blueprint/UserWidget.h"
#include "Components/Image.h"
#include "CoreMinimal.h"
#include "MiniMapWidget.generated.h"

/**
 * Mini-map widget to display character position and surroundings
 * Intended to be placed in the HUD/Main UI
 */
UCLASS()
class AXIOMDRIVELEGENDS_API UMiniMapWidget : public UUserWidget {
  GENERATED_BODY()

public:
  /** Image widget for the map render target/texture */
  UPROPERTY(meta = (BindWidget))
  UImage *MapImage;

  /** Image widget for the player indicator arrow */
  UPROPERTY(meta = (BindWidget))
  UImage *PlayerIcon;

  /** Zoom level of the mini-map */
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MiniMap")
  float ZoomLevel = 1.0f;

protected:
  virtual void NativeConstruct() override;
  virtual void NativeTick(const FGeometry &MyGeometry,
                          float InDeltaTime) override;
};
