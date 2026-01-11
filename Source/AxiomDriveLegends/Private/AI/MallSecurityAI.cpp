#include "AI/MallSecurityAI.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"

AMallSecurityAI::AMallSecurityAI() { PrimaryActorTick.bCanEverTick = true; }

void AMallSecurityAI::Tick(float DeltaTime) {
  Super::Tick(DeltaTime);

  if (!bIsLockdownActive) {
    CheckForTrespassers();
  }
}

void AMallSecurityAI::InitiateMallLockdown() {
  if (bIsLockdownActive)
    return;

  bIsLockdownActive = true;
  UE_LOG(LogTemp, Warning,
         TEXT("SECURITY: Initiating Mall Lockdown (Shutters Closing, Police "
              "Notified)"));

  // Logic: In a real implementation, this would trigger an event on the Mall
  // Manager to close shutters and spawn more security/police.
}

void AMallSecurityAI::CheckForTrespassers() {
  // Basic logic to find players in restricted volumes
  // (Actual volume check would likely be in a trigger volume or specialized
  // perception)
}

bool AMallSecurityAI::HasClearance(AActor *InActor) const {
  if (!InActor)
    return false;

  // Mock check: In a full game, we'd check the player's inventory for a "Staff
  // Pass"
  return false;
}
