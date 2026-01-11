#pragma once

#include "CoreMinimal.h"
#include "Data/VehicleRarityData.h" // For Enum
#include "GameFramework/Actor.h"
#include "VehicleMeetManager.generated.h"

UCLASS()
class AXIOMDRIVELEGENDS_API AVehicleMeetManager : public AActor {
  GENERATED_BODY()

public:
  AVehicleMeetManager();

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Events")
  EVehicleType MeetType = EVehicleType::Sport;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Events")
  float MeetRadius = 5000.0f;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Social Tension")
  float DistrictTension = 0.0f;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Social Tension")
  float RiotThreshold = 0.8f;

  UFUNCTION(BlueprintCallable, Category = "Events")
  void StartMeet();

  UFUNCTION(BlueprintCallable, Category = "Events")
  void RegisterPolicePatrol();

  /** Called when police enter the radius */
  UFUNCTION(BlueprintCallable, Category = "Events")
  void TriggerPoliceBust();

  UFUNCTION(BlueprintCallable, Category = "Social Tension")
  void IncreaseTension(float Amount);

protected:
  virtual void BeginPlay() override;

  void ScatterAttendees();

  TArray<AActor *> AttendingVehicles; // Keep track of spawned cars
};
