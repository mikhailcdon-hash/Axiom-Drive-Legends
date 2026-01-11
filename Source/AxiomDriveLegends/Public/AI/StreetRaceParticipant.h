#pragma once

// clang-format off
#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "StreetRaceParticipant.generated.h"
// clang-format on

UINTERFACE(MinimalAPI)
class UStreetRaceParticipant : public UInterface {
  GENERATED_BODY()
};

/**
 * Interface for characters or vehicles that can participate in street races.
 */
class AXIOMDRIVELEGENDS_API IStreetRaceParticipant {
  GENERATED_BODY()

public:
  /** NPC provides a personality-based reaction to being challenged */
  UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "AI|Racing")
  void OnRaceChallenged(AActor *Challenger, float ProposedWager);
};
