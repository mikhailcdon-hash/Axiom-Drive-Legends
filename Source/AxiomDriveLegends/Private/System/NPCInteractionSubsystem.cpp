#include "System/NPCInteractionSubsystem.h"
#include "Characters/AxiomCharacter.h"
#include "Kismet/GameplayStatics.h"

FString
UNPCInteractionSubsystem::GetReputationDialogue(AActor *Interactor,
                                                EReputationType DominantType) {
  AAxiomCharacter *Player =
      Cast<AAxiomCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
  if (!Player)
    return "Hello.";

  if (DominantType == EReputationType::Fear &&
      Player->Reputation.Fear > 50.0f) {
    return FearLines[FMath::RandRange(0, FearLines.Num() - 1)];
  } else if (DominantType == EReputationType::Respect &&
             Player->Reputation.Respect > 50.0f) {
    return RespectLines[FMath::RandRange(0, RespectLines.Num() - 1)];
  }

  return "Nice day in Arora Falls, isn't it?";
}

void UNPCInteractionSubsystem::CheckForEmergentEvents(AActor *PlayerActor) {
  AAxiomCharacter *Player = Cast<AAxiomCharacter>(PlayerActor);
  if (!Player)
    return;

  if (Player->Reputation.Fear > 80.0f) {
    // Example: Cops are 50% more likely to report your location
    UE_LOG(LogTemp, Warning,
           TEXT("Identity: High Fear! Citizens are reporting your location to "
                "police."));
  }

  if (Player->Reputation.Respect > 80.0f) {
    // Example: Hidden discount logic
    UE_LOG(
        LogTemp, Log,
        TEXT(
            "Identity: High Respect! Black market items are now 15% cheaper."));
  }
}
