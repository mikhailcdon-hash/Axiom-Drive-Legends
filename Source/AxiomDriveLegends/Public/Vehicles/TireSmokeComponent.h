#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "NiagaraComponent.h"
#include "TireSmokeComponent.generated.h"

/**
 * Component that manages high-fidelity Niagara Fluid tire smoke simulations.
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class AXIOMDRIVELEGENDS_API UTireSmokeComponent : public UActorComponent {
  GENERATED_BODY()

public:
  UTireSmokeComponent();

  /** Spawns or updates the Niagara Fluid emitter based on tire slip intensity
   */
  UFUNCTION(BlueprintCallable, Category = "Vehicles|VFX")
  void UpdateSmokeEmission(float SlipValue);

  /** Updates the aerodynamic wake effect based on car velocity */
  UFUNCTION(BlueprintCallable, Category = "Vehicles|VFX")
  void UpdateAerodynamics(FVector Velocity);

  /** Binds the world's wind direction to the smoke's acceleration */
  UFUNCTION(BlueprintCallable, Category = "Vehicles|VFX")
  void ApplyWorldWind(FVector WindVector);

  /** Updates Lumen/MegaLights interaction for volumetric scattering */
  UFUNCTION(BlueprintCallable, Category = "Vehicles|VFX")
  void UpdateLightingRefinement(FLinearColor AmbientColor,
                                float LightScatterScale);

protected:
  /** The Niagara System template for volumetric fluid smoke */
  UPROPERTY(EditDefaultsOnly, Category = "Vehicles|VFX")
  class UNiagaraSystem *SmokeSystemTemplate;

  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vehicles|VFX")
  UNiagaraComponent *ActiveSmokeComponent;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicles|VFX")
  float SlipThreshold = 0.3f;

  /** SVT Caching for PS5/M5 Max Optimization */
  UPROPERTY(EditDefaultsOnly, Category = "Vehicles|VFX")
  bool bUseSVTCaching = true;

  UPROPERTY(EditDefaultsOnly, Category = "Vehicles|VFX")
  int32 MaxSVTMemoryMB = 256;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicles|VFX")
  float MaxDissipationRate = 1.0f;

private:
  bool bIsEmitting = false;
};
