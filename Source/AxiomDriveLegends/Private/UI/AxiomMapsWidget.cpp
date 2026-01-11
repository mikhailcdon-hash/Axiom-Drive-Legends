#include "UI/AxiomMapsWidget.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "System/AxiomNavigationManager.h"

void UAxiomMapsWidget::NativeConstruct() { Super::NativeConstruct(); }

void UAxiomMapsWidget::OnMapClicked(FVector2D ScreenPosition) {
  FVector WorldLocation = ScreenToWorldLocation(ScreenPosition);
  SetDestination(WorldLocation);
}

void UAxiomMapsWidget::SetDestination(FVector WorldLocation) {
  CurrentDestination = WorldLocation;
  bHasDestination = true;

  // Find Navigation Manager on player pawn
  APlayerController *PC = UGameplayStatics::GetPlayerController(this, 0);
  if (PC && PC->GetPawn()) {
    UAxiomNavigationManager *NavManager =
        PC->GetPawn()->FindComponentByClass<UAxiomNavigationManager>();
    if (NavManager) {
      NavManager->SetGPSTarget(WorldLocation);
      UE_LOG(LogTemp, Log, TEXT("Maps: Destination set via Phone UI"));
    } else {
      UE_LOG(LogTemp, Warning,
             TEXT("Maps: Navigation Manager not found on player pawn"));
    }
  }
}

void UAxiomMapsWidget::ClearDestination() {
  bHasDestination = false;

  APlayerController *PC = UGameplayStatics::GetPlayerController(this, 0);
  if (PC && PC->GetPawn()) {
    UAxiomNavigationManager *NavManager =
        PC->GetPawn()->FindComponentByClass<UAxiomNavigationManager>();
    if (NavManager) {
      NavManager->ClearRoute();
    }
  }
}

FVector UAxiomMapsWidget::ScreenToWorldLocation(FVector2D ScreenPos) {
  // Mock implementation - in real game, this would:
  // 1. Convert screen coords to world space using camera projection
  // 2. Raycast to terrain to get actual world location
  // For now, return a placeholder location

  APlayerController *PC = UGameplayStatics::GetPlayerController(this, 0);
  if (PC && PC->GetPawn()) {
    FVector PlayerLoc = PC->GetPawn()->GetActorLocation();
    // Mock: offset from player based on screen position
    float OffsetX = (ScreenPos.X - 0.5f) * 10000.0f;
    float OffsetY = (ScreenPos.Y - 0.5f) * 10000.0f;

    return PlayerLoc + FVector(OffsetX, OffsetY, 0.0f);
  }

  return FVector::ZeroVector;
}
