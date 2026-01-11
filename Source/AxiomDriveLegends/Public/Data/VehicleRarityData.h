#pragma once

// clang-format off
#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "VehicleRarityData.generated.h"
// clang-format on

/** Vehicle Archetypes */
UENUM(BlueprintType)
enum class EVehicleType : uint8 {
  Tuner UMETA(DisplayName = "Tuner"),
  Muscle UMETA(DisplayName = "Muscle"),
  Sport UMETA(DisplayName = "Sport"),
  Exotic UMETA(DisplayName = "Exotic"),
  Hyper UMETA(DisplayName = "Hyper"),
  Legend UMETA(DisplayName = "Legend"),
  Utility UMETA(DisplayName = "Utility")
};

UENUM(BlueprintType)
enum class EBrandPersonality : uint8 { Utility, Luxury, Tuner, Hyper, Classic };

UCLASS(BlueprintType)
class AXIOMDRIVELEGENDS_API UVehicleRarityData : public UPrimaryDataAsset {
  GENERATED_BODY()

public:
  UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Rarity")
  FString VehicleName;

  /** Total units allowed in the world. 1 = Unique. */
  UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Rarity",
            meta = (ClampMin = "1"))
  int32 UnitCount = 100;

  /** If true, this vehicle spawns at a specific World Location until unlocked
   */
  UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Rarity")
  bool bIsLockedLocation = false;

  /** The specific coordinate for 1-of-1 spawns (e.g., Arora Falls Garage) */
  UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Rarity",
            meta = (EditCondition = "bIsLockedLocation"))
  FVector WorldConstraintLocation;

  /** Returns true if this is a 1-of-1 Legendary */
  UFUNCTION(BlueprintCallable, Category = "Rarity")
  bool IsLegendary() const;
};
