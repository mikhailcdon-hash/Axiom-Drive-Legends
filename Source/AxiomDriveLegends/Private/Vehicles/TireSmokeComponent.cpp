#include "Vehicles/TireSmokeComponent.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"

UTireSmokeComponent::UTireSmokeComponent() {
  PrimaryActorTick.bCanEverTick = false;
}

void UTireSmokeComponent::UpdateSmokeEmission(float SlipValue) {
  if (SlipValue >= SlipThreshold) {
    if (!ActiveSmokeComponent && SmokeSystemTemplate) {
      ActiveSmokeComponent = UNiagaraFunctionLibrary::SpawnSystemAttached(
          SmokeSystemTemplate, GetOwner()->GetRootComponent(), NAME_None,
          FVector::ZeroVector, FRotator::ZeroVector,
          EAttachLocation::KeepRelativeOffset, true);
    }

    if (ActiveSmokeComponent) {
      ActiveSmokeComponent->SetVariableFloat(TEXT("User.SlipIntensity"),
                                             SlipValue);
      ActiveSmokeComponent->Activate();
      bIsEmitting = true;
      UE_LOG(LogTemp, Verbose, TEXT("Smoke: Emitting at intensity %f"),
             SlipValue);
    }
  } else if (bIsEmitting && ActiveSmokeComponent) {
    ActiveSmokeComponent->Deactivate();
    bIsEmitting = false;
    UE_LOG(LogTemp, Verbose, TEXT("Smoke: Ceasing emission."));
  }
}

void UTireSmokeComponent::UpdateAerodynamics(FVector Velocity) {
  if (ActiveSmokeComponent && bIsEmitting) {
    // Bind velocity to External Force for aerodynamic turbulence/wake
    ActiveSmokeComponent->SetVariableVec3(TEXT("User.VehicleVelocity"),
                                          Velocity);
  }
}

void UTireSmokeComponent::ApplyWorldWind(FVector WindVector) {
  if (ActiveSmokeComponent) {
    // Bind world wind to fluid acceleration
    ActiveSmokeComponent->SetVariableVec3(TEXT("User.AmbientWind"), WindVector);
  }
}

void UTireSmokeComponent::UpdateLightingRefinement(FLinearColor AmbientColor,
                                                   float LightScatterScale) {
  if (ActiveSmokeComponent) {
    // Enable Heterogeneous Volume scattering parameters
    ActiveSmokeComponent->SetVariableLinearColor(TEXT("User.AlbedoColor"),
                                                 AmbientColor);
    ActiveSmokeComponent->SetVariableFloat(TEXT("User.ScatterIntensity"),
                                           LightScatterScale);

    UE_LOG(LogTemp, Log,
           TEXT("Smoke: Updated lighting scattering with color %s"),
           *AmbientColor.ToString());
  }
}
