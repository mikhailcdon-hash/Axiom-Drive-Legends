#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "MassTrafficConfig.generated.h"

USTRUCT(BlueprintType)
struct FBiomeTrafficSettings {
  GENERATED_BODY()

  UPROPERTY(EditAnywhere, BlueprintReadWrite)
  float DensityMultiplier = 1.0f;

  UPROPERTY(EditAnywhere, BlueprintReadWrite)
  float SpeedLimitKmh = 50.0f;

  UPROPERTY(EditAnywhere, BlueprintReadWrite)
  bool bAllowLargeTrucks = true;

  UPROPERTY(EditAnywhere, BlueprintReadWrite)
  bool bAllowStreetRacing = false; // Only true in Bustlong/Arora at night
};

/**
 * Configuration for Mass Entity Traffic Simulation
 */
UCLASS(BlueprintType)
class AXIOMDRIVELEGENDS_API UMassTrafficConfig : public UDataAsset {
  GENERATED_BODY()

public:
  UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Traffic")
  FBiomeTrafficSettings BustlongSettings;

  UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Traffic")
  FBiomeTrafficSettings AroraSettings;

  UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Traffic")
  FBiomeTrafficSettings WastelandSettings;
};
