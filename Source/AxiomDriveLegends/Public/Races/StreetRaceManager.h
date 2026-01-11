#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "StreetRaceManager.generated.h"

USTRUCT(BlueprintType)
struct FWagerConfig {
  GENERATED_BODY()

  UPROPERTY(EditAnywhere, BlueprintReadWrite)
  float CashAXD = 0.0f;

  UPROPERTY(EditAnywhere, BlueprintReadWrite)
  FString PinkSlipVehicleID;

  UPROPERTY(EditAnywhere, BlueprintReadWrite)
  float RepReward = 10.0f;
};

/**
 * Singleton Manager for street racing logic.
 */
UCLASS()
class AXIOMDRIVELEGENDS_API AStreetRaceManager : public AActor {
  GENERATED_BODY()

public:
  AStreetRaceManager();

  /** Starts a point-to-point race between two participants */
  UFUNCTION(BlueprintCallable, Category = "Racing")
  void InitiateRace(AActor *Participant1, AActor *Participant2,
                    FWagerConfig Wager);

  /** Returns true if the environment is suitable for street racing (Nighttime)
   */
  UFUNCTION(BlueprintPure, Category = "Racing")
  bool IsNighttime() const;

  /** Handles race completion and reward distribution */
  UFUNCTION(BlueprintCallable, Category = "Racing")
  void HandleRaceFinish(AActor *Winner, AActor *Loser, FWagerConfig Wager);

protected:
  virtual void BeginPlay() override;

private:
  static AStreetRaceManager *Instance;
};
