#include "AI/NPCVocalRandomizer.h"
#include "AudioDevice.h"
#include "Kismet/GameplayStatics.h"

UNPCVocalRandomizer::UNPCVocalRandomizer() {
  PrimaryActorTick.bCanEverTick = false;
}

void UNPCVocalRandomizer::PlayReactionLine(ENPCReactionTier Tier) {
  FString Phrase = GetPhraseForTier(Tier);
  float RandomPitch =
      FMath::FRandRange(0.85f, 1.15f); // Audio Modulation: Pitch shift

  UE_LOG(LogTemp, Log, TEXT("NPC [%d]: %s (Pitch: %.2f)"), (int32)Personality,
         *Phrase, RandomPitch);

  // Logic: In a real project, we'd use UGameplayStatics::PlaySoundAtLocation
  // with a SoundMix or AudioComponent to apply the pitch modulation.
}

FString UNPCVocalRandomizer::GetPhraseForTier(ENPCReactionTier Tier) const {
  if (Tier == ENPCReactionTier::Nudge) {
    switch (Personality) {
    case ENPCPersonality::Polite:
      return TEXT("Oh, pardon me!");
    case ENPCPersonality::Grumpy:
      return TEXT("Watch where you're going!");
    case ENPCPersonality::Nervous:
      return TEXT("Oops! Sorry!");
    case ENPCPersonality::Aggressive:
      return TEXT("Hey! Watch it!");
    }
  } else if (Tier == ENPCReactionTier::Stumble) {
    switch (Personality) {
    case ENPCPersonality::Polite:
      return TEXT("Whoa! Careful there!");
    case ENPCPersonality::Grumpy:
      return TEXT("Dumbass! Look at the road!");
    case ENPCPersonality::Nervous:
      return TEXT("Help! What was that?!");
    case ENPCPersonality::Aggressive:
      return TEXT("You want to go, buddy?! Watch out!");
    }
  } else if (Tier == ENPCReactionTier::Ragdoll) {
    return TEXT("[SCREAMING] Call an ambulance!");
  }

  return TEXT("...");
}
