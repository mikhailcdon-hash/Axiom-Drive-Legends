#include "Characters/VitalsComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Vehicles/AxiomVehicle.h"

UVitalsComponent::UVitalsComponent() {
  PrimaryComponentTick.bCanEverTick = true;
}

void UVitalsComponent::BeginPlay() { Super::BeginPlay(); }

void UVitalsComponent::TickComponent(
    float DeltaTime, ELevelTick TickType,
    FActorComponentTickFunction *ThisTickFunction) {
  Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

  // Deplete stats (Simulated 24h cycle speed)
  float DepletionRate = 0.5f * DeltaTime;
  Hunger = FMath::Clamp(Hunger - DepletionRate, 0.0f, 100.0f);
  Thirst = FMath::Clamp(Thirst - (DepletionRate * 1.5f), 0.0f,
                        100.0f); // Thirst depletes faster

  CheckFatigue();
}

void UVitalsComponent::Consume(float Amount, EConsumableType Type) {
  if (Type == EConsumableType::Water || Type == EConsumableType::EnergyDrink) {
    Thirst = FMath::Clamp(Thirst + Amount, 0.0f, 100.0f);
  } else {
    Hunger = FMath::Clamp(Hunger + Amount, 0.0f, 100.0f);
  }

  UE_LOG(LogTemp, Log, TEXT("Consumed item. Hunger: %f, Thirst: %f"), Hunger,
         Thirst);
}

void UVitalsComponent::CheckFatigue() {
  if (Hunger < 10.0f || Thirst < 10.0f) {
    if (!bIsFatigued) {
      bIsFatigued = true;
      ApplyVehicleDebuff(0.5f); // 50% Control Loss
      UE_LOG(LogTemp, Warning,
             TEXT("Accessing Vitals: FATIGUE DETECTED. Applying Debuff."));
    }
  } else {
    if (bIsFatigued) {
      bIsFatigued = false;
      ApplyVehicleDebuff(0.0f); // Restore Control
      UE_LOG(LogTemp, Log, TEXT("Vitals Restored. Fatigue cleared."));
    }
  }
}

void UVitalsComponent::ApplyVehicleDebuff(float Severity) {
  // Try to find the pawn this component is attached to (or if it IS the pawn)
  AActor *Owner = GetOwner();
  AAxiomVehicle *Vehicle = Cast<AAxiomVehicle>(Owner);

  // If not directly on vehicle, maybe checked via controller?
  // For simplicity, handle direct attachment first.
  if (Vehicle) {
    Vehicle->SetSteeringDebuff(Severity);
  }
}
