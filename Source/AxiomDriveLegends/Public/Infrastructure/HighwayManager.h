#pragma once

#include "CoreMinimal.h"
#include "Components/SplineComponent.h"
#include "GameFramework/Actor.h"
#include "HighwayManager.generated.h"

UCLASS()
class AXIOMDRIVELEGENDS_API AHighwayManager : public AActor {
  GENERATED_BODY()

public:
  AHighwayManager();

  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Spline")
  USplineComponent *HighwaySpline;

  // Configurable Locations for Biomes
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Config")
  FVector SouthLocation;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Config")
  FVector MiddleLocation;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Config")
  FVector NorthLocation;

  UFUNCTION(BlueprintCallable, Category = "Generation")
  void GenerateGlobalSpline();

  UFUNCTION(BlueprintCallable, Category = "Generation")
  void SnapToLandscape();

  UFUNCTION(BlueprintCallable, Category = "Generation")
  void SpawnSmartObjects();

protected:
  virtual void BeginPlay() override;
};
