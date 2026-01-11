#include "Vehicles/VehiclePartComponent.h"

UVehiclePartComponent::UVehiclePartComponent() {
  PrimaryComponentTick.bCanEverTick = false;
  // Defaults
  PartType = EVehiclePartType::Hood;
}

void UVehiclePartComponent::BeginPlay() { Super::BeginPlay(); }
