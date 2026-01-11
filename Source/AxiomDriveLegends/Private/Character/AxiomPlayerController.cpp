#include "Character/AxiomPlayerController.h"
#include "EnhancedInputSubsystems.h"

void AAxiomPlayerController::BeginPlay() {
  Super::BeginPlay();

  if (UEnhancedInputLocalPlayerSubsystem *Subsystem =
          ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(
              GetLocalPlayer())) {
    if (DefaultMappingContext) {
      Subsystem->AddMappingContext(DefaultMappingContext, 0);
      UE_LOG(LogTemp, Log,
             TEXT("Input: Enhanced Input Mapping Context Added."));
    }
  }
}

void AAxiomPlayerController::PlayDualSenseHaptics(float Intensity,
                                                  float Duration) {
  // Mock Haptic implementation
  UE_LOG(LogTemp, Log,
         TEXT("Haptics: Playing Vibration Intensity %f for %f sec"), Intensity,
         Duration);

  // In a real implementation:
  // APlayerController::PlayDynamicForceFeedback(...);
}

void AAxiomPlayerController::SetAdaptiveTriggerResistance(float Resistance) {
  // Mock Generic Trigger Resistance
  UE_LOG(LogTemp, Log,
         TEXT("Haptics: Setting Adaptive Trigger Resistance to %f"),
         Resistance);
}
