#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DynamicWindManager.generated.h"

/**
 * Singleton-style Manager for global dynamic wind effects.
 * Interfaces with Chaos Cloth and environmental VFX.
 */
UCLASS()
class AXIOMDRIVELEGENDS_API ADynamicWindManager : public AActor {
  GENERATED_BODY()

public:
  ADynamicWindManager();

  /** Returns the global wind direction and strength */
  UFUNCTION(BlueprintPure, Category = "Environment|Wind")
  FVector GetGlobalWindVector() const { return WindDirection * WindStrength; }

  /** Updates the global wind settings and notifies listeners */
  UFUNCTION(BlueprintCallable, Category = "Environment|Wind")
  void UpdateGlobalWind(FVector NewDirection, float NewStrength);

  /** Registers a cloth mesh for procedural wind fluttering */
  UFUNCTION(BlueprintCallable, Category = "Environment|Wind")
  void RegisterClothActor(USkeletalMeshComponent *ClothMesh);

protected:
  virtual void BeginPlay() override;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Environment|Wind")
  FVector WindDirection = FVector(1.0f, 0.0f, 0.0f);

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Environment|Wind")
  float WindStrength = 1.0f;

  /** Current flutter frequency for Chaos Cloth procedural effects */
  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Environment|Wind")
  float FlutterFrequency = 1.5f;

private:
  static ADynamicWindManager *Instance;
};
