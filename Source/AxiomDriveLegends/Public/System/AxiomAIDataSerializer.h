#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "AxiomAIDataSerializer.generated.h"

/**
 * Utility class to convert game data into structured JSON for AI consumption.
 */
UCLASS()
class AXIOMDRIVELEGENDS_API UAxiomAIDataSerializer : public UObject {
  GENERATED_BODY()

public:
  /** Serializes vehicle stats and history */
  UFUNCTION(BlueprintPure, Category = "AI|Data")
  static FString SerializeVehicleData(AActor *Vehicle);

  /** Serializes economy and market conditions */
  UFUNCTION(BlueprintPure, Category = "AI|Data")
  static FString SerializeEconomyState(float GlobalReputation, float HeatLevel);
};
