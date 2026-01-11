#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "VehicleModifierComponent.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class AXIOMDRIVELEGENDS_API UVehicleModifierComponent : public UActorComponent {
  GENERATED_BODY()

public:
  UVehicleModifierComponent();

  /** Applies a lifted suspension offset and dirty material layers */
  UFUNCTION(BlueprintCallable, Category = "Modification")
  void ApplyOffroadKit();

  /** Applies vintage weathering effects */
  UFUNCTION(BlueprintCallable, Category = "Modification")
  void ApplyVintageWear();

protected:
  virtual void BeginPlay() override;
};
