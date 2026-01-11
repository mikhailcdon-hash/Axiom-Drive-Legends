#include "Characters/PedestrianCrossingLogic.h"
#include "Kismet/GameplayStatics.h"
#include "System/TrafficRulesManager.h"

UPedestrianCrossingLogic::UPedestrianCrossingLogic() {
  PrimaryComponentTick.bCanEverTick = false;
}

void UPedestrianCrossingLogic::BeginPlay() {
  Super::BeginPlay();

  // Get LHT setting from Traffic Rules Manager
  UGameInstance *GI = GetWorld()->GetGameInstance();
  if (GI) {
    UTrafficRulesManager *TrafficMgr = GI->GetSubsystem<UTrafficRulesManager>();
    if (TrafficMgr) {
      bIsLeftHandTraffic = TrafficMgr->IsLeftHandTraffic();
    }
  }
}

void UPedestrianCrossingLogic::PerformCrossingCheck() {
  AActor *Owner = GetOwner();
  if (!Owner)
    return;

  if (bIsLeftHandTraffic) {
    // LHT: Look RIGHT first, then LEFT
    UE_LOG(LogTemp, Verbose, TEXT("Pedestrian: Looking RIGHT..."));
    bool RightClear = CheckDirection(Owner->GetActorRightVector());

    UE_LOG(LogTemp, Verbose, TEXT("Pedestrian: Looking LEFT..."));
    bool LeftClear = CheckDirection(-Owner->GetActorRightVector());

    if (RightClear && LeftClear) {
      UE_LOG(LogTemp, Log,
             TEXT("Pedestrian: Safe to cross (LHT check passed)"));
    }
  } else {
    // RHT: Look LEFT first, then RIGHT
    UE_LOG(LogTemp, Verbose, TEXT("Pedestrian: Looking LEFT..."));
    bool LeftClear = CheckDirection(-Owner->GetActorRightVector());

    UE_LOG(LogTemp, Verbose, TEXT("Pedestrian: Looking RIGHT..."));
    bool RightClear = CheckDirection(Owner->GetActorRightVector());

    if (LeftClear && RightClear) {
      UE_LOG(LogTemp, Log,
             TEXT("Pedestrian: Safe to cross (RHT check passed)"));
    }
  }
}

bool UPedestrianCrossingLogic::IsSafeToCross() {
  AActor *Owner = GetOwner();
  if (!Owner)
    return false;

  // Check both directions
  bool RightClear = CheckDirection(Owner->GetActorRightVector());
  bool LeftClear = CheckDirection(-Owner->GetActorRightVector());

  return RightClear && LeftClear;
}

bool UPedestrianCrossingLogic::CheckDirection(FVector Direction) {
  AActor *Owner = GetOwner();
  if (!Owner)
    return false;

  FVector Start = Owner->GetActorLocation();
  FVector End = Start + (Direction * LookDistance);

  FHitResult Hit;
  FCollisionQueryParams Params;
  Params.AddIgnoredActor(Owner);

  // Check for vehicles in this direction
  if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Vehicle,
                                           Params)) {
    float Distance = FVector::Dist(Start, Hit.Location);

    if (Distance < SafetyMargin) {
      UE_LOG(LogTemp, Verbose, TEXT("Pedestrian: Vehicle too close (%.0f cm)"),
             Distance);
      return false; // Not safe
    }
  }

  return true; // Clear
}
