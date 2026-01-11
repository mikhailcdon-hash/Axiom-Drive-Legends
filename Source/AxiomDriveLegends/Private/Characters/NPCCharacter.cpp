#include "Characters/NPCCharacter.h"
#include "System/AxiomGameInstance.h"
#include "System/AxiomWorldMemorySubsystem.h"

ANPCCharacter::ANPCCharacter() { PrimaryActorTick.bCanEverTick = false; }

void ANPCCharacter::BeginPlay() { Super::BeginPlay(); }


FString ANPCCharacter::GenerateDialogue(FString PlayerInput) {
  // Add to memory
  // MemoryContext.Add(PlayerInput); // MemoryContext was removed in favor of
  // Social props

  UAxiomWorldMemorySubsystem *Memory =
      GetWorld()->GetSubsystem<UAxiomWorldMemorySubsystem>();
  float CrimeLevel = Memory ? Memory->GetDistrictCrimeLevel("General") : 0.0f;

  FString Response = "...";

  // Relationship check
  if (RelationshipScore < -0.5f) {
    return FString::Printf(
        TEXT("I've got nothing to say to a thug like you. Beat it, %s."),
        *NPCName);
  }

  // World State check (Recent Crimes)
  if (CrimeLevel > 0.6f) {
    Response = "The streets are a warzone lately. I'm not looking for any more "
               "trouble.";
    if (RelationshipScore > 0.5f) {
      Response += " But for you... I'll listen.";
    } else {
      return Response;
    }
  }

  // Mock "AI" logic
  if (JobTitle.Contains("Mechanic")) {
    if (PlayerInput.Contains("turbo") || PlayerInput.Contains("fast"))
      Response = "You want speed? It'll cost you AXD. I don't work for free.";
    else
      Response = "The name's " + NPCName + ". What's under the hood?";
  } else {
    Response = "Hello there. My name is " + NPCName + ".";
  }

  return Response;
}

void ANPCCharacter::SetBehaviorState(ENPCBehaviorState NewState) {
  BehaviorState = NewState;
  UE_LOG(LogTemp, Log, TEXT("NPC %s state changed to %d"), *GetName(),
         (uint8)BehaviorState);
}

void ANPCCharacter::JoinRiot(AActor *PoliceTarget) {
  if (BehaviorState != ENPCBehaviorState::Aggressive) {
    SetBehaviorState(ENPCBehaviorState::Aggressive);
  }

  if (PoliceTarget) {
    UE_LOG(LogTemp, Warning,
           TEXT("%s is joining the riot against %s! Throwing projectiles..."),
           *GetName(), *PoliceTarget->GetName());
    ThrowProjectile(PoliceTarget);
  }
}

void ANPCCharacter::ThrowProjectile(AActor *Target) {
  if (!Target)
    return;
  UE_LOG(LogTemp, Log, TEXT("%s throws a brick at %s! [Visual FX Placeholder]"),
         *GetName(), *Target->GetName());
  // TODO: Spawn actual AProjectileActor
}
