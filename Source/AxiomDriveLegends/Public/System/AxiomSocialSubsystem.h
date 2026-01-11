#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "AxiomSocialSubsystem.generated.h"

/**
 * Manages the "Social Web" - relationships between NPCs and player.
 */
UCLASS()
class AXIOMDRIVELEGENDS_API UAxiomSocialSubsystem : public UWorldSubsystem {
  GENERATED_BODY()

public:
  /** Records an interaction ripple effect (e.g. helping NPC A raises status
   * with NPC B) */
  void RecordInteraction(FString ActorID, float RelationshipDelta);

  /** Checks if any witnesses are present and spreads rumors */
  void HandleWitnesses(AActor *CrimeActor, FString CrimeType);

  /** Updates the news feed with social developments */
  void RecordSocialEvent(FString RumorDescription);

protected:
  /** Global database of SocialID -> RelationshipScore */
  UPROPERTY()
  TMap<FString, float> GlobalRelationshipMap;
};
