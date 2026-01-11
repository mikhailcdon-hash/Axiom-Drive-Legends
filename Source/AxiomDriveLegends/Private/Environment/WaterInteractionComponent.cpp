#include "Environment/WaterInteractionComponent.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"

UWaterInteractionComponent::UWaterInteractionComponent() {
  PrimaryActorTick.bCanEverTick = false;
}

void UWaterInteractionComponent::UpdateInteraction(float Speed, float Depth) {
  if (Depth > 5.0f && SplashVFX) {
    // Logic: Spawn fluid wakes and foam spray using Niagara
    // In real project, interface with Fluid Flux 3.0 surface advection
    UE_LOG(LogTemp, Verbose,
           TEXT("Water: Creating splashes at depth %.2f (Speed: %.2f)"), Depth,
           Speed);
  }
}
