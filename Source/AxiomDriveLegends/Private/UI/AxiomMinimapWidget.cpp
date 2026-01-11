#include "UI/AxiomMinimapWidget.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "System/AxiomNavigationManager.h"

void UAxiomMinimapWidget::NativeTick(const FGeometry &MyGeometry,
                                     float InDeltaTime) {
  Super::NativeTick(MyGeometry, InDeltaTime);

  UpdatePathVisualization();
}

void UAxiomMinimapWidget::UpdateZoom(float VehicleSpeed) {
  // Auto-zoom based on speed
  // Faster = zoom out for more look-ahead
  float SpeedRatio =
      FMath::Clamp(VehicleSpeed / ZoomSpeedThreshold, 0.0f, 1.0f);

  // Interpolate between max zoom (close) and min zoom (far)
  MinimapZoom = FMath::Lerp(MaxZoom, MinZoom, SpeedRatio);
}

TArray<FVector> UAxiomMinimapWidget::GetPathPoints() const {
  APlayerController *PC = UGameplayStatics::GetPlayerController(this, 0);
  if (PC && PC->GetPawn()) {
    UAxiomNavigationManager *NavManager =
        PC->GetPawn()->FindComponentByClass<UAxiomNavigationManager>();
    if (NavManager) {
      return NavManager->PathPoints;
    }
  }

  return TArray<FVector>();
}

bool UAxiomMinimapWidget::HasActivePath() const {
  APlayerController *PC = UGameplayStatics::GetPlayerController(this, 0);
  if (PC && PC->GetPawn()) {
    UAxiomNavigationManager *NavManager =
        PC->GetPawn()->FindComponentByClass<UAxiomNavigationManager>();
    if (NavManager) {
      return NavManager->bHasActiveRoute;
    }
  }

  return false;
}

void UAxiomMinimapWidget::UpdatePathVisualization() {
  // This function is called every frame to update the path display
  // The actual rendering would be done in Blueprint using the GetPathPoints()
  // function or via a Niagara system that reads the path points

  // For now, just log when path changes (for debugging)
  static int32 LastPathCount = 0;
  int32 CurrentPathCount = GetPathPoints().Num();

  if (CurrentPathCount != LastPathCount) {
    UE_LOG(LogTemp, Verbose, TEXT("Minimap: Path updated (%d points)"),
           CurrentPathCount);
    LastPathCount = CurrentPathCount;
  }
}
