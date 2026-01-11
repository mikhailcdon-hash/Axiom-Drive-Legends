#pragma once

#include "CoreMinimal.h"
#include "AI/StreetRaceParticipant.h"
#include "Components/ActorComponent.h"
#include "RaceInteractionComponent.generated.h"

/**
 * Component that handles NPC racing challenges and wager negotiation.
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class AXIOMDRIVELEGENDS_API URaceInteractionComponent : public UActorComponent {
  GENERATED_BODY()

public:
  URaceInteractionComponent();

  /** Negotiates a wager based on NPC personality and player reputation */
  UFUNCTION(BlueprintCallable, Category = "Racing")
  bool NegotiateWager(float PlayerProposedWager, float PlayerReputation,
                      float &OutCounterWager);

protected:
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Racing")
  float ConfidenceThreshold = 0.5f;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Racing")
  float MinWagerAcceptance = 100.0f;
};
