#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "NPCReactionController.generated.h"

UENUM(BlueprintType)
enum class ENPCReactionTier : uint8 {
  None,
  Nudge,   // Walking speed impact
  Stumble, // Running speed impact
  Ragdoll  // High-speed/Vehicle impact
};

/**
 * Component that manages NPC physical and verbal reactions to collisions.
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class AXIOMDRIVELEGENDS_API UNPCReactionController : public UActorComponent {
  GENERATED_BODY()

public:
  UNPCReactionController();

  /** Processes an impact and triggers the appropriate reaction tier */
  UFUNCTION(BlueprintCallable, Category = "NPC|Reaction")
  void HandleImpact(const FHitResult &Impact, float ImpactForce);

  /** Forces the NPC into a ragdoll state */
  UFUNCTION(BlueprintCallable, Category = "NPC|Reaction")
  void TriggerRagdoll();

protected:
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NPC|Reaction")
  float NudgeThreshold = 200.0f;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NPC|Reaction")
  float StumbleThreshold = 600.0f;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NPC|Reaction")
  float RagdollThreshold = 1200.0f;

private:
  class ACharacter *OwnerCharacter;
  class UNPCVocalRandomizer *VocalComponent;
};
