#include "System/AxiomNavigationManager.h"
#include "Kismet/GameplayStatics.h"
#include "NavigationPath.h"
#include "NavigationSystem.h"

UAxiomNavigationManager::UAxiomNavigationManager() {
  PrimaryComponentTick.bCanEverTick = true;
}

void UAxiomNavigationManager::BeginPlay() { Super::BeginPlay(); }

void UAxiomNavigationManager::TickComponent(
    float DeltaTime, ELevelTick TickType,
    FActorComponentTickFunction *ThisTickFunction) {
  Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

  if (bHasActiveRoute) {
    TimeSinceLastCheck += DeltaTime;

    if (TimeSinceLastCheck >= RerouteCheckInterval) {
      CheckOffPath();
      TimeSinceLastCheck = 0.0f;
    }
  }
}

void UAxiomNavigationManager::SetGPSTarget(FVector TargetLocation) {
  GPSTarget = TargetLocation;
  ComputeRoute();
  UE_LOG(LogTemp, Log, TEXT("Navigation: GPS Target set to %s"),
         *GPSTarget.ToString());
}

void UAxiomNavigationManager::ClearRoute() {
  bHasActiveRoute = false;
  PathPoints.Empty();
  UE_LOG(LogTemp, Log, TEXT("Navigation: Route cleared"));
}

float UAxiomNavigationManager::GetDistanceToDestination() const {
  if (!bHasActiveRoute)
    return -1.0f;

  AActor *Owner = GetOwner();
  if (!Owner)
    return -1.0f;

  return FVector::Dist(Owner->GetActorLocation(), GPSTarget);
}

void UAxiomNavigationManager::ComputeRoute() {
  AActor *Owner = GetOwner();
  if (!Owner) {
    UE_LOG(LogTemp, Warning,
           TEXT("Navigation: No owner for navigation component"));
    return;
  }

  UNavigationSystemV1 *NavSys = UNavigationSystemV1::GetCurrent(GetWorld());
  if (!NavSys) {
    UE_LOG(LogTemp, Warning, TEXT("Navigation: Navigation System not found"));
    return;
  }

  FVector StartLocation = Owner->GetActorLocation();

  // Find path synchronously
  UNavigationPath *NavPath = NavSys->FindPathToLocationSynchronously(
      GetWorld(), StartLocation, GPSTarget, Owner);

  if (NavPath && NavPath->IsValid()) {
    PathPoints = NavPath->PathPoints;
    bHasActiveRoute = true;

    UE_LOG(LogTemp, Log, TEXT("Navigation: Route computed with %d waypoints"),
           PathPoints.Num());
  } else {
    UE_LOG(LogTemp, Warning, TEXT("Navigation: Failed to compute route"));
    bHasActiveRoute = false;
  }
}

void UAxiomNavigationManager::CheckOffPath() {
  if (!bHasActiveRoute || PathPoints.Num() < 2)
    return;

  AActor *Owner = GetOwner();
  if (!Owner)
    return;

  FVector PlayerLocation = Owner->GetActorLocation();
  FVector ClosestPoint = GetClosestPointOnPath(PlayerLocation);

  float DistanceToPath = FVector::Dist2D(PlayerLocation, ClosestPoint);

  if (DistanceToPath > OffPathThreshold) {
    UE_LOG(LogTemp, Warning,
           TEXT("Navigation: Off-path detected (%.0f cm). Rerouting..."),
           DistanceToPath);
    ComputeRoute(); // Recompute from current position
  }
}

FVector UAxiomNavigationManager::GetClosestPointOnPath(
    const FVector &PlayerLocation) const {
  if (PathPoints.Num() == 0)
    return FVector::ZeroVector;

  FVector ClosestPoint = PathPoints[0];
  float MinDistance = FVector::Dist2D(PlayerLocation, PathPoints[0]);

  for (int32 i = 1; i < PathPoints.Num(); i++) {
    float Distance = FVector::Dist2D(PlayerLocation, PathPoints[i]);
    if (Distance < MinDistance) {
      MinDistance = Distance;
      ClosestPoint = PathPoints[i];
    }
  }

  return ClosestPoint;
}
