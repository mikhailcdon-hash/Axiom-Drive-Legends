#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "AxiomNewsSubsystem.generated.h"

/**
 * Handles world events, news headlines, and district-wide consequences.
 */
UCLASS()
class AXIOMDRIVELEGENDS_API UAxiomNewsSubsystem : public UWorldSubsystem {
  GENERATED_BODY()

public:
  /** Broadcasts a world-changing event to the news cycle */
  UFUNCTION(BlueprintCallable, Category = "World News")
  void BroadcastMajorEvent(FString EventDescription, FName DistrictID,
                           float Severity);

  /** Gets current headlines filtered by district or global */
  UFUNCTION(BlueprintPure, Category = "World News")
  TArray<FString> GetRecentHeadlines(FName DistrictID);

  /** Updates district reputation based on recent activity */
  void InfluenceDistrictReputation(FName DistrictID, float Delta);

protected:
  virtual void Initialize(FSubsystemCollectionBase &Collection) override;
};
