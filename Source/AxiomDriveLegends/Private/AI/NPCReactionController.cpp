#include "AI/NPCReactionController.h"
#include "AI/NPCVocalRandomizer.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/Character.h"

UNPCReactionController::UNPCReactionController() {
  PrimaryActorTick.bCanEverTick = false;
}

void UNPCReactionController::HandleImpact(const FHitResult &Impact,
                                          float ImpactForce) {
  if (!OwnerCharacter) {
    OwnerCharacter = Cast<ACharacter>(GetOwner());
    VocalComponent = GetOwner()->FindComponentByClass<UNPCVocalRandomizer>();
  }

  if (!OwnerCharacter)
    return;

  ENPCReactionTier Tier = ENPCReactionTier::None;

  if (ImpactForce >= RagdollThreshold) {
    Tier = ENPCReactionTier::Ragdoll;
    TriggerRagdoll();
  } else if (ImpactForce >= StumbleThreshold) {
    Tier = ENPCReactionTier::Stumble;
    // Logic: Trigger "Stumble" animation montage
  } else if (ImpactForce >= NudgeThreshold) {
    Tier = ENPCReactionTier::Nudge;
    // Logic: Trigger "Nudge" animation montage
  }

  if (Tier != ENPCReactionTier::None && VocalComponent) {
    VocalComponent->PlayReactionLine(Tier);
  }
}

void UNPCReactionController::TriggerRagdoll() {
  if (OwnerCharacter && OwnerCharacter->GetMesh()) {
    OwnerCharacter->GetMesh()->SetSimulatePhysics(true);
    OwnerCharacter->GetMesh()->SetCollisionProfileName(TEXT("Ragdoll"));
    UE_LOG(LogTemp, Warning,
           TEXT("NPC: %s entered RAGDOLL state due to high-speed impact!"),
           *OwnerCharacter->GetName());

    // Logic: After X seconds, try to get back up using "Get Up" animation
  }
}
