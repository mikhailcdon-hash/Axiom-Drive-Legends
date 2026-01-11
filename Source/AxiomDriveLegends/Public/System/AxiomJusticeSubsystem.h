#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "AxiomJusticeSubsystem.generated.h"

/**
 * Handles legal consequences beyond the chase: court, records, and expungement.
 */
UCLASS()
class AXIOMDRIVELEGENDS_API UAxiomJusticeSubsystem : public UWorldSubsystem {
  GENERATED_BODY()

public:
  /** Schedules a court appearance for a set of crimes */
  void ScheduleTrial(TArray<FString> Charges, float DaysInFuture);

  /** Attempts to bribe or corrupt a legal official */
  bool AttemptCorruption(float BribeAmount);

  /** Checks if the player's criminal record blocks an NPC interaction */
  bool HasDisqualifyingRecord() const;

protected:
  UPROPERTY()
  TArray<FString> CriminalRecord;
};
