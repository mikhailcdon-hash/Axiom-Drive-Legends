#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "AxiomGarageSubsystem.generated.h"

UENUM(BlueprintType)
enum class EGarageTier : uint8 {
  Basic,    // 2 Slots, Basic Repairs
  Advanced, // 5 Slots, Mod Station
  Pro,      // 10 Slots, Advanced Tuning
  Legendary // 20 Slots, Illegal Mods & Experimental Parts
};

USTRUCT(BlueprintType)
struct FGarageData {
  GENERATED_BODY()

  UPROPERTY(EditAnywhere, BlueprintReadWrite)
  FName GarageID;

  UPROPERTY(EditAnywhere, BlueprintReadWrite)
  FString District;

  UPROPERTY(EditAnywhere, BlueprintReadWrite)
  EGarageTier Tier = EGarageTier::Basic;

  UPROPERTY(EditAnywhere, BlueprintReadWrite)
  int32 MaxCapacity = 2;

  UPROPERTY(EditAnywhere, BlueprintReadWrite)
  TArray<FString> StoredVehicleIDs;

  UPROPERTY(EditAnywhere, BlueprintReadWrite)
  bool bIsOwned = false;

  UPROPERTY(EditAnywhere, BlueprintReadWrite)
  float PurchasePrice = 10000.0f;

  UPROPERTY(EditAnywhere, BlueprintReadWrite)
  bool bHasMechanic = false;

  UPROPERTY(EditAnywhere, BlueprintReadWrite)
  int32 SecurityLevel = 1;
};

/**
 * Subsystem for managing player garages, vehicle storage, and workshop
 * upgrades.
 */
UCLASS()
class AXIOMDRIVELEGENDS_API UAxiomGarageSubsystem
    : public UGameInstanceSubsystem {
  GENERATED_BODY()

public:
  virtual void Initialize(FSubsystemCollectionBase &Collection) override;

  /** Attempts to purchase a garage */
  UFUNCTION(BlueprintCallable, Category = "Garage")
  bool PurchaseGarage(FName GarageID);

  /** Stores a vehicle in the specified garage */
  UFUNCTION(BlueprintCallable, Category = "Garage")
  bool StoreVehicle(FName GarageID, FString VehicleID);

  /** Retrieves a vehicle from the specified garage */
  UFUNCTION(BlueprintCallable, Category = "Garage")
  bool RetrieveVehicle(FName GarageID, FString VehicleID);

  /** Upgrades garage security or capacity */
  UFUNCTION(BlueprintCallable, Category = "Garage")
  bool UpgradeGarage(FName GarageID, bool bUpgradeSecurity);

  /** Hires a mechanic for the garage */
  UFUNCTION(BlueprintCallable, Category = "Garage")
  bool HireMechanic(FName GarageID);

  /** Performs a high-performance tune-up */
  UFUNCTION(BlueprintCallable, Category = "Garage")
  bool PerformTuning(FName GarageID, FString VehicleID, float AXDCost);

  /** Installs an illegal mod with a risk of police detection */
  UFUNCTION(BlueprintCallable, Category = "Garage")
  bool InstallIllegalMod(FName GarageID, FString VehicleID, FString ModName,
                         float AXDCost);

  UFUNCTION(BlueprintPure, Category = "Garage")
  FGarageData GetGarageData(FName GarageID) const;

  UFUNCTION(BlueprintPure, Category = "Garage")
  TArray<FGarageData> GetAllGarages() const;

private:
  UPROPERTY()
  TMap<FName, FGarageData> Garages;

  void InitializeDefaultGarages();
  void CheckForGarageTheft();
};
