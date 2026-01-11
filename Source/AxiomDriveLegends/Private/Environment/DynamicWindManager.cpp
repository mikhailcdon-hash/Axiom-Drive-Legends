#include "Environment/DynamicWindManager.h"
#include "Components/SkeletalMeshComponent.h"

ADynamicWindManager *ADynamicWindManager::Instance = nullptr;

ADynamicWindManager::ADynamicWindManager() {
  PrimaryActorTick.bCanEverTick = true;
}

void ADynamicWindManager::BeginPlay() {
  Super::BeginPlay();
  Instance = this;
}

void ADynamicWindManager::UpdateGlobalWind(FVector NewDirection,
                                           float NewStrength) {
  WindDirection = NewDirection.GetSafeNormal();
  WindStrength = FMath::Clamp(NewStrength, 0.0f, 10.0f);

  // Logic: Update Niagara World Wind and Dynamic Wind Plugin parameters
  UE_LOG(LogTemp, Log,
         TEXT("WindManager: Global wind updated to %s (Strength: %.2f)"),
         *WindDirection.ToString(), WindStrength);
}

void ADynamicWindManager::RegisterClothActor(
    USkeletalMeshComponent *ClothMesh) {
  if (ClothMesh) {
    // Set Chaos Cloth wind properties from Control Rig
    // ClothMesh->SetClothWind(WindDirection, WindStrength);
    UE_LOG(LogTemp, Log,
           TEXT("WindManager: Registered %s for procedural flutter."),
           *ClothMesh->GetName());
  }
}
