#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PedestrianCrossingLogic.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class AXIOMDRIVELEGENDS_API UPedestrianCrossingLogic : public UActorComponent {
  GENERATED_BODY()

public:
  UPedestrianCrossingLogic();

  UPROPERTY(EditDefaultsOnly, Category = "Crossing")
  float LookDistance = 1000.0f; // Distance to check for vehicles

  UPROPERTY(EditDefaultsOnly, Category = "Crossing")
  float SafetyMargin = 500.0f; // Minimum safe distance from vehicles

  UFUNCTION(BlueprintCallable, Category = "Crossing")
  bool IsSafeToCross();

  UFUNCTION(BlueprintCallable, Category = "Crossing")
  void PerformCrossingCheck();

protected:
  virtual void BeginPlay() override;

private:
  bool CheckDirection(FVector Direction);
  bool bIsLeftHandTraffic = true;
};
