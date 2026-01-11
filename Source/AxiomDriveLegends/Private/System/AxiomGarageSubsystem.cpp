#include "System/AxiomGarageSubsystem.h"
#include "Kismet/GameplayStatics.h"
#include "System/AxiomGameInstance.h"

void UAxiomGarageSubsystem::Initialize(FSubsystemCollectionBase &Collection) {
  Super::Initialize(Collection);
  InitializeDefaultGarages();
}

void UAxiomGarageSubsystem::InitializeDefaultGarages() {
  // Basic Garage in Bustlong
  FGarageData BustlongBasic;
  BustlongBasic.GarageID = TEXT("Garage_Bustlong_01");
  BustlongBasic.District = TEXT("Bustlong");
  BustlongBasic.Tier = EGarageTier::Basic;
  BustlongBasic.MaxCapacity = 2;
  BustlongBasic.PurchasePrice = 15000.0f;
  Garages.Add(BustlongBasic.GarageID, BustlongBasic);

  // Advanced Garage in Arora Falls
  FGarageData AroraAdvanced;
  AroraAdvanced.GarageID = TEXT("Garage_Arora_01");
  AroraAdvanced.District = TEXT("Arora Falls");
  AroraAdvanced.Tier = EGarageTier::Advanced;
  AroraAdvanced.MaxCapacity = 5;
  AroraAdvanced.PurchasePrice = 150000.0f;
  Garages.Add(AroraAdvanced.GarageID, AroraAdvanced);

  // Legendary Garage in The Glitch
  FGarageData GlitchLegendary;
  GlitchLegendary.GarageID = TEXT("Garage_Glitch_01");
  GlitchLegendary.District = TEXT("The Glitch");
  GlitchLegendary.Tier = EGarageTier::Legendary;
  GlitchLegendary.MaxCapacity = 20;
  GlitchLegendary.PurchasePrice = 2500000.0f;
  Garages.Add(GlitchLegendary.GarageID, GlitchLegendary);
}

bool UAxiomGarageSubsystem::PurchaseGarage(FName GarageID) {
  if (!Garages.Contains(GarageID))
    return false;
  if (Garages[GarageID].bIsOwned)
    return false;

  UAxiomGameInstance *GI = Cast<UAxiomGameInstance>(GetGameInstance());
  if (GI && GI->RemoveFunds(Garages[GarageID].PurchasePrice)) {
    Garages[GarageID].bIsOwned = true;
    UE_LOG(LogTemp, Warning, TEXT("Garage: Purchased %s for %.2f AXD"),
           *GarageID.ToString(), Garages[GarageID].PurchasePrice);
    return true;
  }

  return false;
}

bool UAxiomGarageSubsystem::StoreVehicle(FName GarageID, FString VehicleID) {
  if (!Garages.Contains(GarageID) || !Garages[GarageID].bIsOwned)
    return false;
  if (Garages[GarageID].StoredVehicleIDs.Num() >= Garages[GarageID].MaxCapacity)
    return false;

  Garages[GarageID].StoredVehicleIDs.Add(VehicleID);
  UE_LOG(LogTemp, Log, TEXT("Garage: Stored vehicle %s in %s"), *VehicleID,
         *GarageID.ToString());
  return true;
}

bool UAxiomGarageSubsystem::RetrieveVehicle(FName GarageID, FString VehicleID) {
  if (!Garages.Contains(GarageID) || !Garages[GarageID].bIsOwned)
    return false;

  if (Garages[GarageID].StoredVehicleIDs.Contains(VehicleID)) {
    Garages[GarageID].StoredVehicleIDs.Remove(VehicleID);
    UE_LOG(LogTemp, Log, TEXT("Garage: Retrieved vehicle %s from %s"),
           *VehicleID, *GarageID.ToString());
    return true;
  }

  return false;
}

bool UAxiomGarageSubsystem::UpgradeGarage(FName GarageID,
                                          bool bUpgradeSecurity) {
  if (!Garages.Contains(GarageID) || !Garages[GarageID].bIsOwned)
    return false;

  UAxiomGameInstance *GI = Cast<UAxiomGameInstance>(GetGameInstance());
  if (!GI)
    return false;

  if (bUpgradeSecurity) {
    float UpgradeCost = 5000.0f * Garages[GarageID].SecurityLevel;
    if (GI->RemoveFunds(UpgradeCost)) {
      Garages[GarageID].SecurityLevel++;
      UE_LOG(LogTemp, Log, TEXT("Garage: Upgraded security to level %d"),
             Garages[GarageID].SecurityLevel);
      return true;
    }
  } else {
    // Upgrade Capacity
    float UpgradeCost = 20000.0f;
    if (GI->RemoveFunds(UpgradeCost)) {
      Garages[GarageID].MaxCapacity += 2;
      UE_LOG(LogTemp, Log, TEXT("Garage: Upgraded capacity to %d"),
             Garages[GarageID].MaxCapacity);
      return true;
    }
  }

  return false;
}

bool UAxiomGarageSubsystem::HireMechanic(FName GarageID) {
  if (!Garages.Contains(GarageID) || !Garages[GarageID].bIsOwned ||
      Garages[GarageID].bHasMechanic)
    return false;

  UAxiomGameInstance *GI = Cast<UAxiomGameInstance>(GetGameInstance());
  if (GI && GI->RemoveFunds(10000.0f)) {
    Garages[GarageID].bHasMechanic = true;
    UE_LOG(LogTemp, Log, TEXT("Garage: Hired mechanic for %s"),
           *GarageID.ToString());
    return true;
  }

  return false;
}

bool UAxiomGarageSubsystem::PerformTuning(FName GarageID, FString VehicleID,
                                          float AXDCost) {
  if (!Garages.Contains(GarageID) || !Garages[GarageID].bIsOwned ||
      !Garages[GarageID].bHasMechanic)
    return false;

  UAxiomGameInstance *GI = Cast<UAxiomGameInstance>(GetGameInstance());
  if (GI && GI->RemoveFunds(AXDCost)) {
    UE_LOG(LogTemp, Warning,
           TEXT("Garage: Tuning performed on %s. Performance increased!"),
           *VehicleID);
    // Logic: Apply handling/speed multipliers to the vehicle save data
    return true;
  }
  return false;
}

bool UAxiomGarageSubsystem::InstallIllegalMod(FName GarageID, FString VehicleID,
                                              FString ModName, float AXDCost) {
  if (!Garages.Contains(GarageID) ||
      Garages[GarageID].Tier < EGarageTier::Legendary)
    return false;

  UAxiomGameInstance *GI = Cast<UAxiomGameInstance>(GetGameInstance());
  if (GI && GI->RemoveFunds(AXDCost)) {
    UE_LOG(
        LogTemp, Error,
        TEXT("Garage: ILLEGAL MOD (%s) installed on %s. Shady mechanic used."),
        *ModName, *VehicleID);

    // Risk factor: 20% chance of police tip-off
    if (FMath::FRand() < 0.2f) {
      GI->ReportSocialInfraction(25.0f);
      UE_LOG(LogTemp, Error,
             TEXT("Garage: Police received a tip about illegal mods!"));
    }
    return true;
  }
  return false;
}

void UAxiomGarageSubsystem::CheckForGarageTheft() {
  for (auto &Pair : Garages) {
    FGarageData &Data = Pair.Value;
    if (Data.bIsOwned && Data.StoredVehicleIDs.Num() > 0) {
      float TheftChance = 0.05f / Data.SecurityLevel;
      if (FMath::FRand() < TheftChance) {
        FString StolenID = Data.StoredVehicleIDs[0];
        Data.StoredVehicleIDs.RemoveAt(0);
        UE_LOG(LogTemp, Error,
               TEXT("CRITICAL: Garage %s was ROBBED! Vehicle %s stolen."),
               *Data.GarageID.ToString(), *StolenID);
        // Logic: Trigger a recovery mission
      }
    }
  }
}

FGarageData UAxiomGarageSubsystem::GetGarageData(FName GarageID) const {
  if (Garages.Contains(GarageID)) {
    return Garages[GarageID];
  }
  return FGarageData();
}

TArray<FGarageData> UAxiomGarageSubsystem::GetAllGarages() const {
  TArray<FGarageData> AllGarages;
  Garages.GenerateValueArray(AllGarages);
  return AllGarages;
}
