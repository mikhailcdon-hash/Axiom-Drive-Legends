#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "AxiomGameInstance.generated.h"

UENUM(BlueprintType)
enum class EServiceType : uint8 { Fire, Police };

UENUM(BlueprintType)
enum class EWeaponType : uint8 { None, Pistol, SMG, EMP, SpikeStrip };

USTRUCT(BlueprintType)
struct FAxiomItem {
  GENERATED_BODY()

  UPROPERTY(EditAnywhere, BlueprintReadWrite)
  FString ItemName;

  UPROPERTY(EditAnywhere, BlueprintReadWrite)
  bool bIsStolen = false;

  UPROPERTY(EditAnywhere, BlueprintReadWrite)
  float Value = 0.0f;
};

/**
 * Persists data across levels. Manages the Axiom Dollar (AXD) economy.
 */
UCLASS()
class AXIOMDRIVELEGENDS_API UAxiomGameInstance : public UGameInstance {
  GENERATED_BODY()

public:
  UAxiomGameInstance();

  /** Current Funds in AXD (Axiom Dollars) */
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Economy")
  float CurrentFunds = 50000.0f; // Start with 50k

  UFUNCTION(BlueprintCallable, Category = "Economy")
  void AddFunds(float Amount);

  /** Returns true if funds were successfully removed */
  UFUNCTION(BlueprintCallable, Category = "Economy")
  bool RemoveFunds(float Amount);

  UFUNCTION(BlueprintPure, Category = "Economy")
  FString GetCurrencySymbol() const { return TEXT("AXD"); }

  // --- BLACK MARKET ---

  UFUNCTION(BlueprintCallable, Category = "Black Market")
  void PurchaseWeapon(EWeaponType Weapon, float Cost);

  UFUNCTION(BlueprintCallable, Category = "Black Market")
  void EquipWeapon(EWeaponType Weapon);

  UPROPERTY(BlueprintReadOnly, Category = "Black Market")
  EWeaponType EquippedWeapon = EWeaponType::None;

  UPROPERTY(BlueprintReadOnly, Category = "Black Market")
  TArray<EWeaponType> OwnedWeapons;

  // --- GLOBAL WORLD STATE ---

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "World State")
  float GlobalCivilUnrest = 0.0f;

  UFUNCTION(BlueprintCallable, Category = "World State")
  void SetCivilUnrest(float Value);

  // --- SOCIAL HEAT ---

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Social")
  float StreetHeat = 0.0f;

  UFUNCTION(BlueprintCallable, Category = "Social")
  void ReportSocialInfraction(float Intensity);

  // --- JAIL SYSTEM ---

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Social|Jail")
  bool bIsInJail = false;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Social|Jail")
  float RemainingSentenceTime = 0.0f;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Social|Vehicle")
  bool bIsVehicleImpounded = false;

  // --- FACTION PRESSURE ---

  /** Key factions: "Police", "Gangs", "Corporations", "Military" */
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Factions")
  TMap<FName, float> FactionReputation;

  UFUNCTION(BlueprintCallable, Category = "Factions")
  void UpdateFactionReputation(FName FactionID, float Delta);
};
