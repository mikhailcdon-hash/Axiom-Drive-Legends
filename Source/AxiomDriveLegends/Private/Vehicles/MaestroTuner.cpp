#include "Vehicles/MaestroTuner.h"
#include "Vehicles/AxiomVehicle.h"
#include "Vehicles/VehicleModifierComponent.h"

UMaestroTuner::UMaestroTuner() { PrimaryComponentTick.bCanEverTick = false; }

void UMaestroTuner::BeginPlay() { Super::BeginPlay(); }

void UMaestroTuner::ProcessNaturalLanguageRequest(AActor *TargetVehicle,
                                                  FString Prompt) {
  if (!TargetVehicle)
    return;

  UE_LOG(LogTemp, Log,
         TEXT("Maestro connecting to Gemini 3 Pro... Processing Prompt: '%s'"),
         *Prompt);

  // Mock AI Interpretation
  FString InterpretedPreset = "Stock";

  if (Prompt.Contains("menacing") || Prompt.Contains("dark") ||
      Prompt.Contains("bat")) {
    InterpretedPreset = "Stealth_Bomber";
  } else if (Prompt.Contains("fast") || Prompt.Contains("race") ||
             Prompt.Contains("F1")) {
    InterpretedPreset = "Track_Day";
  } else if (Prompt.Contains("dirt") || Prompt.Contains("offroad") ||
             Prompt.Contains("wasteland")) {
    InterpretedPreset = "Dakar_Rally";
  }

  UE_LOG(LogTemp, Log, TEXT("AI Interpretation Complete. Applying Preset: %s"),
         *InterpretedPreset);
  ApplyPreset(TargetVehicle, InterpretedPreset);
}

void UMaestroTuner::ApplyPreset(AActor *Vehicle, FString PresetName) {
  // Apply logic based on preset
  // In a full implementation, this would spawn PartComponents and set
  // Materials.

  // Example: If Dakar Rally, use the Modifier Component from Phase 5
  if (PresetName == "Dakar_Rally") {
    UVehicleModifierComponent *ModComp =
        Vehicle->FindComponentByClass<UVehicleModifierComponent>();
    if (ModComp) {
      ModComp->ApplyOffroadKit();
    }
  } else {
    UE_LOG(LogTemp, Log, TEXT("Applied cosmetic parts for %s"), *PresetName);
  }

  // Recalculate stats on the vehicle
  AAxiomVehicle *AxiomCar = Cast<AAxiomVehicle>(Vehicle);
  if (AxiomCar) {
    AxiomCar->RecalculateStats();
  }
}
