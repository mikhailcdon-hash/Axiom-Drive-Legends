#pragma once

#include "CoreMinimal.h"
#include "AI/NPCReactionController.h"
#include "Components/ActorComponent.h"
#include "NPCVocalRandomizer.generated.h"

UENUM(BlueprintType)
enum class ENPCPersonality : uint8 { Polite, Grumpy, Nervous, Aggressive };

/**
 * Component that manages NPC vocal reactions with personality-based
 * randomization and audio modulation.
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class AXIOMDRIVELEGENDS_API UNPCVocalRandomizer : public UActorComponent {
  GENERATED_BODY()

public:
  UNPCVocalRandomizer();

  /** Plays a vocal line based on personality and reaction tier */
  UFUNCTION(BlueprintCallable, Category = "NPC|Vocal")
  void PlayReactionLine(ENPCReactionTier Tier);

protected:
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NPC|Vocal")
  ENPCPersonality Personality = ENPCPersonality::Polite;

  /** Base voice pack for this NPC */
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NPC|Vocal")
  TArray<TSoftObjectPtr<USoundBase>> VoiceLines;

private:
  FString GetPhraseForTier(ENPCReactionTier Tier) const;
};
