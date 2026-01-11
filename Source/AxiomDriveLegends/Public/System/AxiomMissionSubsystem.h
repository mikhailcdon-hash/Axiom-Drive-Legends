#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "AxiomMissionSubsystem.generated.h"

USTRUCT(BlueprintType)
struct FCheckpointData {
  GENERATED_BODY()

  UPROPERTY(EditAnywhere, BlueprintReadWrite)
  FVector Location;

  UPROPERTY(EditAnywhere, BlueprintReadWrite)
  float Radius = 500.0f;

  UPROPERTY(EditAnywhere, BlueprintReadWrite)
  int32 Order = 0;
};

USTRUCT(BlueprintType)
struct FCustomRaceData {
  GENERATED_BODY()

  UPROPERTY(EditAnywhere, BlueprintReadWrite)
  FName RaceID;

  UPROPERTY(EditAnywhere, BlueprintReadWrite)
  TArray<FCheckpointData> Checkpoints;

  UPROPERTY(EditAnywhere, BlueprintReadWrite)
  float BestTime = 0.0f;

  UPROPERTY(EditAnywhere, BlueprintReadWrite)
  FString CreatorName;
};

/**
 * Subsystem for creating, managing, and sharing custom player-made races and
 * missions.
 */
UCLASS()
class AXIOMDRIVELEGENDS_API UAxiomMissionSubsystem
    : public UGameInstanceSubsystem {
  GENERATED_BODY()

public:
  /** Starts a custom race creation session */
  UFUNCTION(BlueprintCallable, Category = "Missions|Creator")
  void StartRaceCreation(FName RaceID);

  /** Adds a checkpoint at the current location */
  UFUNCTION(BlueprintCallable, Category = "Missions|Creator")
  void AddCheckpoint(FVector Location);

  /** Saves the current custom race */
  UFUNCTION(BlueprintCallable, Category = "Missions|Creator")
  bool SaveRace();

  /** Starts a custom race */
  UFUNCTION(BlueprintCallable, Category = "Missions")
  bool PlayRace(FName RaceID);

private:
  UPROPERTY()
  FCustomRaceData CurrentEditingRace;

  UPROPERTY()
  TMap<FName, FCustomRaceData> SavedRaces;
};
