#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DeformableTerrainComponent.generated.h"

/**
 * Manages real-time soil/sand deformation and Nanite ground clutter shifts.
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class AXIOMDRIVELEGENDS_API UDeformableTerrainComponent
    : public UActorComponent {
  GENERATED_BODY()

public:
  UDeformableTerrainComponent();

  /** Creates physical ruts in the terrain using Physics Fields */
  UFUNCTION(BlueprintCallable, Category = "Environment|Terrain")
  void DeformAtLocation(FVector Location, float TireRadius,
                        float CompressionForce);

protected:
  /** Field System template for terrain indentation */
  UPROPERTY(EditDefaultsOnly, Category = "Environment|Terrain")
  class UFieldSystem *DeformFieldTemplate;

  /** Radius of foliage/clutter influence */
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Environment|Terrain")
  float InfluenceRadius = 150.0f;
};
