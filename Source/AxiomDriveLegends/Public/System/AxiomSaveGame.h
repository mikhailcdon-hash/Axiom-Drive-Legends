#pragma once

// clang-format off
#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "System/GameSettings.h"
#include "AxiomSaveGame.generated.h"
// clang-format on

/**
 * Persists player data including MetaHuman DNA and world progress.
 */
UCLASS()
class AXIOMDRIVELEGENDS_API UAxiomSaveGame : public USaveGame {
  GENERATED_BODY()

public:
  /** Saved game settings */
  UPROPERTY(VisibleAnywhere, Category = "Settings")
  FGameSettings GameSettings;

  /** Unique DNA string for MetaHuman body/face configuration */
  UPROPERTY(VisibleAnywhere, Category = "Character")
  FString BodyDNAString;

  /** Player's last world coordinate (e.g., Safehouse) */
  UPROPERTY(VisibleAnywhere, Category = "World")
  FVector LastKnownLocation;

  /** Current wallet balance in AXD */
  UPROPERTY(VisibleAnywhere, Category = "Economy")
  float SavedFunds;

  /** List of owned vehicle IDs */
  UPROPERTY(VisibleAnywhere, Category = "Progression")
  TArray<FString> OwnedVehicles;

  /** Persistent history of world events for News App */
  UPROPERTY(VisibleAnywhere, Category = "World")
  TArray<FString> EventHistory;

  /** Multi-session state of destructible buildings (ID -> Health) */
  UPROPERTY(VisibleAnywhere, Category = "World")
  TMap<FString, float> PersistentBuildings;

  /** Perception of districts (Dangerous, Wealthy, etc.) */
  UPROPERTY(VisibleAnywhere, Category = "World")
  TMap<FName, float> DistrictHeat;

  UAxiomSaveGame();
};
