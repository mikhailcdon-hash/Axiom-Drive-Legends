#include "World/JailCellActor.h"
#include "Kismet/GameplayStatics.h"
#include "System/AxiomGameInstance.hpp"

AJailCellActor::AJailCellActor() { PrimaryActorTick.bCanEverTick = false; }

void AJailCellActor::BeginPlay() { Super::BeginPlay(); }

void AJailCellActor::InteractWithBed() {
  UAxiomGameInstance *GI =
      Cast<UAxiomGameInstance>(UGameplayStatics::GetGameInstance(this));
  if (!GI || !GI->bIsInJail)
    return;

  // Logic: Show Time Skip UI (Mocked as immediate skip for logic test)
  UE_LOG(LogTemp, Log,
         TEXT("Jail: Interacting with bed. Current Sentence: %.2f"),
         GI->RemainingSentenceTime);
}

void AJailCellActor::PassTime(float HoursToSkip) {
  UAxiomGameInstance *GI =
      Cast<UAxiomGameInstance>(UGameplayStatics::GetGameInstance(this));
  if (!GI)
    return;

  float SecondsToSkip = HoursToSkip * 3600.0f;
  GI->RemainingSentenceTime =
      FMath::Max(GI->RemainingSentenceTime - SecondsToSkip, 0.0f);

  UE_LOG(LogTemp, Warning,
         TEXT("Jail: Time skipped by %.2f hours. Remaining: %.2f"), HoursToSkip,
         GI->RemainingSentenceTime);

  CheckSentenceCompletion();
}

void AJailCellActor::CheckSentenceCompletion() {
  UAxiomGameInstance *GI =
      Cast<UAxiomGameInstance>(UGameplayStatics::GetGameInstance(this));
  if (GI && GI->RemainingSentenceTime <= 0.0f) {
    GI->bIsInJail = false;

    APawn *PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
    if (PlayerPawn) {
      PlayerPawn->SetActorLocation(ReleaseLocation);
      UE_LOG(
          LogTemp, Warning,
          TEXT("Jail: Sentence served. Releasing player at Police Station."));

      // Logic: Play release cutscene/fade from black
    }
  }
}
