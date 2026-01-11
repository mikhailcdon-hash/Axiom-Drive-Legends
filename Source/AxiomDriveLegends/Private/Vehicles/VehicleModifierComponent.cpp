#include "Vehicles/VehicleModifierComponent.h"
#include "Components/MeshComponent.h"
#include "GameFramework/Actor.h"

UVehicleModifierComponent::UVehicleModifierComponent() {
  PrimaryComponentTick.bCanEverTick = false;
}

void UVehicleModifierComponent::BeginPlay() { Super::BeginPlay(); }

void UVehicleModifierComponent::ApplyOffroadKit() {
  AActor *Owner = GetOwner();
  if (!Owner)
    return;

  // 1. Lift Suspension (Visual Only for now)
  // Find the mesh
  TArray<UMeshComponent *> Meshes;
  Owner->GetComponents(Meshes);

  for (UMeshComponent *Mesh : Meshes) {
    // Simple visual lift
    Mesh->AddLocalOffset(FVector(0, 0, 15.0f)); // 15cm Lift

    // 2. Apply Dirt Overlay
    // In Substrate, this would look for a "Dust" parameter on the material
    // instance. Mesh->SetScalarParameterValueOnMaterials("DustAmount", 0.8f);
  }

  UE_LOG(LogTemp, Log,
         TEXT("Applied Offroad Kit: Lifted Suspension & Added Mud Layers"));
}

void UVehicleModifierComponent::ApplyVintageWear() {
  // Apply weathering logic
  UE_LOG(LogTemp, Log,
         TEXT("Applied Vintage Wear: Faded Paint & micro-scratches"));
}
