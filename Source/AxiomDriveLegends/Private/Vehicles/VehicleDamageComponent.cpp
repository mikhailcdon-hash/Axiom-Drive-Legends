#include "Vehicles/VehicleDamageComponent.h"
#include "Kismet/GameplayStatics.h"
#include "System/AxiomGameInstance.h"

UVehicleDamageComponent::UVehicleDamageComponent() {
  PrimaryActorTick.bCanEverTick = false;
}

void UVehicleDamageComponent::HandleImpact(float Impulse, FVector HitLocation) {
  if (Impulse > SevereImpactThreshold) {
    TriggerMedicalEmercency();
  } else if (Impulse > 1000.0f) {
    float Severity = (Impulse - 1000.0f) / (SevereImpactThreshold - 1000.0f);
    ApplyPerformancePentalty(Severity);
  }
}

void UVehicleDamageComponent::ApplyPerformancePentalty(float Severity) {
  TopSpeedMultiplier = FMath::Clamp(1.0f - (Severity * 0.4f), 0.5f, 1.0f);
  SteeringPullAmount = Severity * 0.2f; // Random bias applied to steering input

  UE_LOG(LogTemp, Warning,
         TEXT("Vehicle: Impact detected! Performance reduced (Speed: %.2fx, "
              "Pull: %.2f)"),
         TopSpeedMultiplier, SteeringPullAmount);
}

void UVehicleDamageComponent::TriggerMedicalEmercency() {
  UAxiomGameInstance *GI =
      Cast<UAxiomGameInstance>(UGameplayStatics::GetGameInstance(this));
  if (GI) {
    UE_LOG(LogTemp, Error,
           TEXT("Vehicle: SEVERE CRASH! Player incapacitated."));
    // Logic: Fade to black, deduct hospital fee, respawn.
    GI->ReportMedicalEmergency(500.0f);
  }
}
