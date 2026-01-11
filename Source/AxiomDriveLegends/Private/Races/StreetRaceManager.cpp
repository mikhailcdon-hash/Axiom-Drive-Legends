#include "Races/StreetRaceManager.h"
#include "Kismet/GameplayStatics.h"
#include "System/AxiomGameInstance.h"

AStreetRaceManager *AStreetRaceManager::Instance = nullptr;

AStreetRaceManager::AStreetRaceManager() {
  PrimaryActorTick.bCanEverTick = true;
}

void AStreetRaceManager::BeginPlay() {
  Super::BeginPlay();
  Instance = this;
}

void AStreetRaceManager::InitiateRace(AActor *Participant1,
                                      AActor *Participant2,
                                      FWagerConfig Wager) {
  if (!IsNighttime()) {
    UE_LOG(LogTemp, Warning,
           TEXT("Racing: Cannot start race. It's too bright outside!"));
    return;
  }

  UE_LOG(LogTemp, Log,
         TEXT("Racing: Race initiated between %s and %s for %.2f AXD!"),
         *Participant1->GetName(), *Participant2->GetName(), Wager.CashAXD);

  // Logic: Define Start/End waypoints and trigger AI racing behavior
}

bool AStreetRaceManager::IsNighttime() const {
  // Logic: In a real project, check UAxiomGameInstance or World Settings for
  // TimeOfDay Mocking nighttime as true for development
  return true;
}

void AStreetRaceManager::HandleRaceFinish(AActor *Winner, AActor *Loser,
                                          FWagerConfig Wager) {
  UAxiomGameInstance *GI =
      Cast<UAxiomGameInstance>(UGameplayStatics::GetGameInstance(this));
  if (GI) {
    GI->AddFunds(Wager.CashAXD);
    UE_LOG(LogTemp, Log, TEXT("Racing: %s won! Rewarded %.2f AXD."),
           *Winner->GetName(), Wager.CashAXD);
  }
}
