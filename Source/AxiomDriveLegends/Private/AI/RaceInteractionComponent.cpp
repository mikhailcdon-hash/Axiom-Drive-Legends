#include "AI/RaceInteractionComponent.h"

URaceInteractionComponent::URaceInteractionComponent() {
  PrimaryActorTick.bCanEverTick = false;
}

bool URaceInteractionComponent::NegotiateWager(float PlayerProposedWager,
                                               float PlayerReputation,
                                               float &OutCounterWager) {
  // Logic: NPC checks personality and reputation
  // Mocking acceptance logic:
  if (PlayerProposedWager < MinWagerAcceptance) {
    OutCounterWager = MinWagerAcceptance * 1.5f;
    UE_LOG(
        LogTemp, Log,
        TEXT("RaceInteraction: NPC mocks your low wager. Proposing %.2f AXD."),
        OutCounterWager);
    return false;
  }

  if (PlayerReputation < ConfidenceThreshold) {
    UE_LOG(LogTemp, Warning,
           TEXT("RaceInteraction: NPC doesn't know you. Challenge REJECTED."));
    return false;
  }

  UE_LOG(LogTemp, Log,
         TEXT("RaceInteraction: Challenge ACCEPTED for %.2f AXD!"),
         PlayerProposedWager);
  return true;
}
