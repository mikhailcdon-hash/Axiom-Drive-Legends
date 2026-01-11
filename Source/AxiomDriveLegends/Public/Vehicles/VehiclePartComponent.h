#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "VehiclePartComponent.generated.h"

UENUM(BlueprintType)
enum class EVehiclePartType : uint8 {
  Hood,
  Spoiler,
  BumperFront,
  BumperRear,
  SideSkirt,
  Wheel,
  Exhaust,
  EngineBay
};

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class AXIOMDRIVELEGENDS_API UVehiclePartComponent : public USceneComponent {
  GENERATED_BODY()

public:
  UVehiclePartComponent();

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle Part")
  EVehiclePartType PartType;

  /** Mass added (or subtracted if negative) to the vehicle. In kg. */
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle Part")
  float MassModifier = 0.0f;

  /** Drag coefficient modifier. Negative means more aerodynamic. */
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle Part")
  float DragModifier = 0.0f;

  /** If true, this part is considered "Aftermarket" or "Modified" */
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle Part")
  bool bIsAftermarket = false;

protected:
  virtual void BeginPlay() override;
};
