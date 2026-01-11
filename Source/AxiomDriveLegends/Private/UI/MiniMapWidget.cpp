#include "UI/MiniMapWidget.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"

void UMiniMapWidget::NativeConstruct() {
  Super::NativeConstruct();
  // Initialization logic for material dynamic instance if using render target
}

void UMiniMapWidget::NativeTick(const FGeometry &MyGeometry,
                                float InDeltaTime) {
  Super::NativeTick(MyGeometry, InDeltaTime);

  // Update Player Icon Rotation
  APawn *PlayerPawn = GetOwningPlayerPawn();
  if (PlayerPawn && PlayerIcon) {
    float Yaw = PlayerPawn->GetActorRotation().Yaw;
    PlayerIcon->SetRenderTransformAngle(Yaw);

    // In a real implementation, you would also update the MapImage material
    // parameters to pan the map texture based on player X/Y coordinates
  }
}
