#include "Infrastructure/HighwayManager.h"
#include "Kismet/GameplayStatics.h"
#include "LandscapeProxy.h"

AHighwayManager::AHighwayManager() {
  PrimaryActorTick.bCanEverTick = false;

  HighwaySpline =
      CreateDefaultSubobject<USplineComponent>(TEXT("HighwaySpline"));
  RootComponent = HighwaySpline;

  // Default approx locations (conceptually)
  SouthLocation = FVector(0, -4000000, 1000); // -40km Y
  MiddleLocation = FVector(0, 0, 5000);       // Center
  NorthLocation = FVector(0, 4000000, 2000);  // +40km Y
}

void AHighwayManager::BeginPlay() { Super::BeginPlay(); }

void AHighwayManager::GenerateGlobalSpline() {
  HighwaySpline->ClearSplinePoints();

  // Add Points (South -> Middle -> North -> South Loop?)
  // Or just a line. User said "Connects the three biomes".

  // Point 1: South
  HighwaySpline->AddSplinePoint(SouthLocation, ESplineCoordinateSpace::World);

  // Point 2: Middle
  HighwaySpline->AddSplinePoint(MiddleLocation, ESplineCoordinateSpace::World);

  // Point 3: North
  HighwaySpline->AddSplinePoint(NorthLocation, ESplineCoordinateSpace::World);

  // Optional: Loop Back?
  // HighwaySpline->SetClosedLoop(true);

  UE_LOG(LogTemp, Log, TEXT("Highway Spline Generated with 3 Control Points"));
}

void AHighwayManager::SnapToLandscape() {
  const int32 NumPoints = HighwaySpline->GetNumberOfSplinePoints();

  for (int32 i = 0; i < NumPoints; ++i) {
    // Increase resolution by adding intermediate points?
    // For now just snap control points or resampling logic.

    FVector PointLoc = HighwaySpline->GetLocationAtSplinePoint(
        i, ESplineCoordinateSpace::World);
    FVector Start = PointLoc + FVector(0, 0, 50000); // High up
    FVector End = PointLoc - FVector(0, 0, 50000);   // Deep down

    FHitResult Hit;
    FCollisionQueryParams Params;
    Params.AddIgnoredActor(this);

    // Raycast against WorldStatic (Landscape)
    if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_WorldStatic,
                                             Params)) {
      HighwaySpline->SetLocationAtSplinePoint(
          i, Hit.Location + FVector(0, 0, 50), ESplineCoordinateSpace::World);
    }
  }
  UE_LOG(LogTemp, Log, TEXT("Highway Snapped to Landscape"));
}

void AHighwayManager::SpawnSmartObjects() {
  // Logic to spawn triggers along the spline in Bustlong area (South)
  // We check spline distance/location. If Y < -20000 (South), spawn.

  float Len = HighwaySpline->GetSplineLength();
  float Step = 10000.0f; // Every 100m

  for (float D = 0; D < Len; D += Step) {
    FVector Loc = HighwaySpline->GetLocationAtDistanceAlongSpline(
        D, ESplineCoordinateSpace::World);

    if (Loc.Y < -20000.0f) // Bustlong Area
    {
      // Spawn Trigger Placeholder
      // In real project: GetWorld()->SpawnActor<ASmartObjectTrigger>(...)
      UE_LOG(LogTemp, Log, TEXT("Spawning Street Meet Trigger at %s"),
             *Loc.ToString());
    }
  }
}
