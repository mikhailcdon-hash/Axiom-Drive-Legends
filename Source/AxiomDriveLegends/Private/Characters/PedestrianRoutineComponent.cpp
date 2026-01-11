#include "Characters/PedestrianRoutineComponent.h"
#include "AIController.h"
#include "GameFramework/Character.h"

UPedestrianRoutineComponent::UPedestrianRoutineComponent() {
  PrimaryComponentTick.bCanEverTick = true;
}

void UPedestrianRoutineComponent::BeginPlay() { Super::BeginPlay(); }

void UPedestrianRoutineComponent::TickComponent(
    float DeltaTime, ELevelTick TickType,
    FActorComponentTickFunction *ThisTickFunction) {
  Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

  switch (CurrentState) {
  case EPedestrianState::Wandering:
    HandleWandering();
    break;
  case EPedestrianState::Fleeing:
    HandleFleeing();
    break;
  default:
    break;
  }
}

void UPedestrianRoutineComponent::ReactToChaos(FVector SourceLocation,
                                               float Intensity) {
  if (Intensity > 50.0f) {
    CurrentState = EPedestrianState::Fleeing;
    UE_LOG(LogTemp, Warning, TEXT("NPC: Panicking and fleeing from chaos!"));
  } else {
    CurrentState = EPedestrianState::Watching;
    UE_LOG(LogTemp, Log, TEXT("NPC: Watching curiosity-inducing event."));
  }
}

void UPedestrianRoutineComponent::UpdateState() {
  // Routine logic (shopping vs wandering)
}

void UPedestrianRoutineComponent::HandleWandering() {
  // Logic: Move to next random waypoint
}

void UPedestrianRoutineComponent::HandleFleeing() {
  // Logic: Run away from SourceLocation
}
