#include "World/BlackMarketDealer.h"

ABlackMarketDealer::ABlackMarketDealer() {
  PrimaryActorTick.bCanEverTick = false;
}

void ABlackMarketDealer::BeginPlay() {
  Super::BeginPlay();
  // Mock "Red Neon" marker logic
  UE_LOG(LogTemp, Log,
         TEXT("BlackMarketDealer spawned in alley. Look for Red Neon."));
}

void ABlackMarketDealer::Interact(UAxiomGameInstance *GameInstance) {
  if (!GameInstance)
    return;

  // Check Heat (Mock logic: Assuming Heat is low for now)
  bool bTooHot = false; // TODO: Check actual heat from GameState/Police
  if (HeatTolerance < 20.0f)
    bTooHot = true;

  if (bTooHot) {
    UE_LOG(LogTemp, Warning, TEXT("Dealer: 'Too much heat! Get out of here!'"));
    return;
  }

  UE_LOG(LogTemp, Log,
         TEXT("Dealer: 'Got some hardware if you have the coin.'"));

  // Mock Transaction: Buy Pistol
  GameInstance->PurchaseWeapon(EWeaponType::Pistol, 500.0f);
  GameInstance->EquipWeapon(EWeaponType::Pistol);
}

void ABlackMarketDealer::SellMilitaryHardware(UAxiomGameInstance *GameInstance,
                                              FName AssetID) {
  if (!GameInstance)
    return;

  float Payout = 0.0f;
  if (AssetID == "MilitaryJet_Parts")
    Payout = 50000.0f;
  else if (AssetID == "Fuel_Rod")
    Payout = 2500.0f;
  else if (AssetID == "Stinger_Missile_Pod")
    Payout = 15000.0f;
  else
    Payout = 1000.0f;

  GameInstance->AddFunds(Payout);
  UE_LOG(LogTemp, Warning,
         TEXT("Dealer: 'Damn, that's a find. Here's your %f AXD. Don't tell "
              "anyone where you got this.'"),
         Payout);
}
