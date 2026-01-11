#pragma once

#include "CoreMinimal.h"
#include "Vehicles/AxiomVehicle.h"
#include "FireTruckVehicle.generated.h"

UCLASS()
class AXIOMDRIVELEGENDS_API AFireTruckVehicle : public AAxiomVehicle {
  GENERATED_BODY()

public:
  AFireTruckVehicle();

  UFUNCTION(BlueprintCallable, Category = "Fire Rescue")
  void DispatchTo(FVector TargetLocation);

protected:
  virtual void Tick(float DeltaSeconds) override;

  void ExtinguishFire();

private:
  FVector Destination;
  bool bIsDispatched = false;
};
