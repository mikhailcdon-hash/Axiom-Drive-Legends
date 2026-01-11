#include "World/WorldInteractable.h"

AWorldInteractable::AWorldInteractable() {
  PrimaryActorTick.bCanEverTick = false;
}

void AWorldInteractable::BeginPlay() { Super::BeginPlay(); }

void AWorldInteractable::PerformInteraction(AActor *Interactor) {
  bIsMaintained = true;
  FString Action = (ItemType == EInteractableType::Plant)
                       ? TEXT("Watered")
                       : TEXT("Cleaned/Repaired");
  UE_LOG(LogTemp, Log, TEXT("WorldItem: %s has been %s by %s"), *GetName(),
         *Action, *Interactor->GetName());
}
