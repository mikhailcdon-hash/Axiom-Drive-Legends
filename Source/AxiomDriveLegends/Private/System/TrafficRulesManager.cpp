#include "System/TrafficRulesManager.h"

void UTrafficRulesManager::Initialize(FSubsystemCollectionBase &Collection) {
  Super::Initialize(Collection);

  UE_LOG(LogTemp, Log, TEXT("TrafficRulesManager: Initialized - LHT Mode: %s"),
         bIsLeftHandTraffic ? TEXT("ENABLED") : TEXT("DISABLED"));
}

ETrafficSide UTrafficRulesManager::GetPreferredLane() const {
  // In LHT, vehicles drive on the left side
  // In RHT, vehicles drive on the right side
  return bIsLeftHandTraffic ? ETrafficSide::Left : ETrafficSide::Right;
}

FString UTrafficRulesManager::GetGiveWayDirection() const {
  // In LHT (Australia/UK): Give way to traffic from the RIGHT at roundabouts
  // In RHT (USA/Europe): Give way to traffic from the LEFT at roundabouts
  return bIsLeftHandTraffic ? TEXT("Right") : TEXT("Left");
}

ETrafficSide UTrafficRulesManager::GetDriverSide() const {
  // In LHT countries: Driver sits on the RIGHT (RHD vehicles)
  // In RHT countries: Driver sits on the LEFT (LHD vehicles)
  return bIsLeftHandTraffic ? ETrafficSide::Right : ETrafficSide::Left;
}
