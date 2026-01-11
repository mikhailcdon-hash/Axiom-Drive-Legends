#include "System/AxiomGameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "System/AxiomPoliceSubsystem.h"
#include "Vehicles/FireTruckVehicle.h"
#include "Vehicles/PoliceVehicle.h"

UAxiomGameInstance::UAxiomGameInstance() {}

void UAxiomGameInstance::AddFunds(float Amount) {
  if (Amount <= 0.0f)
    return;

  CurrentFunds += Amount;
  UE_LOG(LogTemp, Log, TEXT("Economy: Added %f AXD. New Balance: %f AXD"),
         Amount, CurrentFunds);
}

bool UAxiomGameInstance::RemoveFunds(float Amount) {
  if (Amount <= 0.0f)
    return false;

  if (CurrentFunds >= Amount) {
    CurrentFunds -= Amount;
    UE_LOG(LogTemp, Log, TEXT("Economy: Removed %f AXD. New Balance: %f AXD"),
           Amount, CurrentFunds);
    return true;
  }

  UE_LOG(LogTemp, Warning,
         TEXT("Economy: Insufficient Funds. Required: %f, Available: %f"),
         Amount, CurrentFunds);
  return false;
}

void UAxiomGameInstance::PurchaseWeapon(EWeaponType Weapon, float Cost) {
  if (RemoveFunds(Cost)) {
    OwnedWeapons.Add(Weapon);
    UE_LOG(LogTemp, Log, TEXT("BlackMarket: Weapon Purchased."));
  }
}


void UAxiomGameInstance::EquipWeapon(EWeaponType Weapon) {
  if (OwnedWeapons.Contains(Weapon) || Weapon == EWeaponType::None) {
    EquippedWeapon = Weapon;
    UE_LOG(LogTemp, Log, TEXT("BlackMarket: Weapon Equipped."));
  } else {
    UE_LOG(LogTemp, Warning,
           TEXT("BlackMarket: Cannot equip weapon not owned!"));
  }
}

void UAxiomGameInstance::CallEmergencyService(EServiceType Service) {
  float Cost = 200.0f;
  if (!RemoveFunds(Cost)) {
    UE_LOG(LogTemp, Warning, TEXT("Service: Insufficient Funds. Call Failed."));
    return;
  }

  // Mock Spawn Location: 1000 units in front of player
  APawn *PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
  if (!PlayerPawn)
    return;

  FVector SpawnLoc = PlayerPawn->GetActorLocation() +
                     (PlayerPawn->GetActorForwardVector() * 2000.0f);
  FRotator SpawnRot = PlayerPawn->GetActorRotation();
  FActorSpawnParameters SpawnParams;
  SpawnParams.SpawnCollisionHandlingOverride =
      ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

  if (Service == EServiceType::Fire) {
    AFireTruckVehicle *Truck = GetWorld()->SpawnActor<AFireTruckVehicle>(
        AFireTruckVehicle::StaticClass(), SpawnLoc, SpawnRot, SpawnParams);
    if (Truck) {
      Truck->DispatchTo(PlayerPawn->GetActorLocation());
      UE_LOG(LogTemp, Log, TEXT("Service: Fire Truck Dispatched!"));
    }
  } else if (Service == EServiceType::Police) {
    APoliceVehicle *Cop = GetWorld()->SpawnActor<APoliceVehicle>(
        APoliceVehicle::StaticClass(), SpawnLoc, SpawnRot, SpawnParams);
    if (Cop) {
      Cop->DispatchProtect(PlayerPawn);
      UE_LOG(LogTemp, Log, TEXT("Service: Police Protection Dispatched!"));
    }
  }
}

void UAxiomGameInstance::SetCivilUnrest(float Value) {
  GlobalCivilUnrest = FMath::Clamp(Value, 0.0f, 1.0f);
  UE_LOG(LogTemp, Log, TEXT("World State: Civil Unrest Updated to %f"),
         GlobalCivilUnrest);
}

void UAxiomGameInstance::ReportSocialInfraction(float Intensity) {
  UAxiomPoliceSubsystem *Police = GetSubsystem<UAxiomPoliceSubsystem>();
  if (Police) {
    ECrimeSeverity Severity = ECrimeSeverity::Minor;
    if (Intensity >= 50.0f)
      Severity = ECrimeSeverity::Major;
    else if (Intensity >= 20.0f)
      Severity = ECrimeSeverity::Moderate;

    Police->ReportPlayerAction(Severity, true, TEXT("Social Infraction"));
  }

  StreetHeat = FMath::Clamp(StreetHeat + (Intensity * 0.1f), 0.0f, 1.0f);
  UE_LOG(LogTemp, Warning, TEXT("Social: Infraction Reported! Street Heat: %f"),
         StreetHeat);
}

void UAxiomGameInstance::ReportMedicalEmergency(float Fee) {
  AddFunds(-Fee);
  UE_LOG(LogTemp, Error,
         TEXT("Medical: Severe crash! Hospitalized. Fee deducted: %.2f AXD"),
         Fee);
  // Logic: Teleport player to HospitalSpawnPoint waypoint
}

void UAxiomGameInstance::UpdateFactionReputation(FName FactionID, float Delta) {
  float &Reputation = FactionReputation.FindOrAdd(FactionID);
  Reputation = FMath::Clamp(Reputation + Delta, -1.0f, 1.0f);

  UE_LOG(LogTemp, Warning, TEXT("Faction: Reputation with %s updated to %f"),
         *FactionID.ToString(), Reputation);

  // Passive behavior-based ripple effects
  if (FactionID == "Police" && Reputation < -0.8f) {
    SetCivilUnrest(GlobalCivilUnrest + 0.1f);
  }
}
