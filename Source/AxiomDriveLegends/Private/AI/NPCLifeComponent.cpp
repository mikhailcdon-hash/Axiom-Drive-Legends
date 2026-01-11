#include "AI/NPCLifeComponent.h"

UNPCLifeComponent::UNPCLifeComponent() { PrimaryActorTick.bCanEverTick = true; }

void UNPCLifeComponent::TickComponent(
    float DeltaTime, ELevelTick TickType,
    FActorComponentTickFunction *ThisTickFunction) {
  Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

  // Slowly decay needs
  Energy = FMath::Clamp(Energy - (DeltaTime * 0.001f), 0.0f, 1.0f);
}

void UNPCLifeComponent::UpdateRoutine(float InGameHour) {
  ENPCRoutineState NewState = CurrentState;

  // Time-based schedule logic
  if (InGameHour >= 6.0f && InGameHour < 8.0f)
    NewState = ENPCRoutineState::Commuting;
  else if (InGameHour >= 8.0f && InGameHour < 17.0f)
    NewState = ENPCRoutineState::Working;
  else if (InGameHour >= 17.0f && InGameHour < 22.0f)
    NewState = ENPCRoutineState::Socializing;
  else
    NewState = ENPCRoutineState::Resting;

  // Trait/Need overrides
  if (Money < 0.2f && Lawfulness < 0.4f) {
    NewState = ENPCRoutineState::CriminalActivity;
  }

  if (NewState != CurrentState) {
    CurrentState = NewState;
    DecideNextActivity();
  }
}

void UNPCLifeComponent::DecideNextActivity() {
  FString StateStr;
  switch (CurrentState) {
  case ENPCRoutineState::Commuting:
    StateStr = TEXT("Commuting to work...");
    break;
  case ENPCRoutineState::Working:
    StateStr = TEXT("At work.");
    break;
  case ENPCRoutineState::Socializing:
    StateStr = TEXT("Meeting friends / Hobbies.");
    break;
  case ENPCRoutineState::Resting:
    StateStr = TEXT("Resting at home.");
    break;
  case ENPCRoutineState::CriminalActivity:
    StateStr = TEXT("PLOTTING CRIME.");
    break;
  default:
    StateStr = TEXT("Doing nothing.");
    break;
  }

  UE_LOG(LogTemp, Log, TEXT("NPC Life: Switching activity to %s"), *StateStr);
}

void UNPCLifeComponent::HandleSocialInteraction(AActor *OtherActor) {
  if (!OtherActor)
    return;

  // Check memory
  if (InteractionMemory.Contains(OtherActor->GetName())) {
    FString PastAction = InteractionMemory[OtherActor->GetName()];
    if (PastAction == TEXT("Robbed")) {
      UE_LOG(LogTemp, Warning, TEXT("NPC %s: 'You again?! Get away from me!'"),
             *GetOwner()->GetName());
      return;
    }
  }

  // Trait-based cooperation
  if (Greed > 0.7f && RiskTolerance > 0.6f) {
    UE_LOG(LogTemp, Log, TEXT("NPC %s: 'Psst. Looking for a deal?'"),
           *GetOwner()->GetName());
  } else {
    UE_LOG(LogTemp, Log, TEXT("NPC %s: 'Nice weather today, isn't it?'"),
           *GetOwner()->GetName());
  }
}
