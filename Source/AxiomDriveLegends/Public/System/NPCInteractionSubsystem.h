#pragma once

#include "CoreMinimal.h"
#include "Characters/AxiomIdentityTypes.h"
#include "Subsystems/WorldSubsystem.h"
#include "NPCInteractionSubsystem.generated.h"

/**
 * Subsystem for managing dynamic NPC interactions based on player reputation
 * and world state.
 */
UCLASS()
class AXIOMDRIVELEGENDS_API UNPCInteractionSubsystem : public UWorldSubsystem {
  GENERATED_BODY()

public:
  /** Returns a dialogue line based on the player's Fear/Respect levels */
  UFUNCTION(BlueprintPure, Category = "Reputation")
  FString GetReputationDialogue(AActor *Interactor,
                                EReputationType DominantType);

  /** Triggers a world event based on high reputation (e.g., street vendor
   * discount, gang ambush) */
  UFUNCTION(BlueprintCallable, Category = "Reputation")
  void CheckForEmergentEvents(AActor *PlayerActor);

private:
  TArray<FString> RespectLines = {
      "Hey! Big fan of your work at the Falling.",
      "Axiom's finest is here. Stay safe out there.",
      "Honored to meet you. The streets are talking about your races."};

  TArray<FString> FearLines = {"Please... I don't want any trouble.",
                               "Just take what you want, don't hurt me!",
                               "Look, I didn't see anything, okay?"};
};
