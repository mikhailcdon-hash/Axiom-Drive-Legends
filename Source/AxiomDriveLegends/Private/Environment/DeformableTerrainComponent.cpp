#include "Environment/DeformableTerrainComponent.h"
#include "Field/FieldSystemActor.h"

UDeformableTerrainComponent::UDeformableTerrainComponent() {
  PrimaryActorTick.bCanEverTick = false;
}

void UDeformableTerrainComponent::DeformAtLocation(FVector Location,
                                                   float TireRadius,
                                                   float CompressionForce) {
  // Logic: Trigger Chaos Physics Field to indent the "Flesh" terrain mesh
  // Logic: Notify Nanite foliage to flatten or shift based on influence radius
  UE_LOG(LogTemp, Verbose, TEXT("Terrain: Deforming soil at %s (Force: %.2f)"),
         *Location.ToString(), CompressionForce);
}
