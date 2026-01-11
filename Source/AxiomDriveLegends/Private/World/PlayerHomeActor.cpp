#include "World/PlayerHomeActor.h"
#include "Kismet/GameplayStatics.h"
#include "System/AxiomPersonalLifeSubsystem.h"

APlayerHomeActor::APlayerHomeActor() { PrimaryActorTick.bCanEverTick = false; }

void APlayerHomeActor::BeginPlay() { Super::BeginPlay(); }

void APlayerHomeActor::OpenWardrobe() {
  UE_LOG(LogTemp, Warning, TEXT("Home: Opening customization UI."));
  // Logic: Trigger MetaHumanCustomizerWidget
}

void APlayerHomeActor::Sleep(float Hours) {
  UAxiomPersonalLifeSubsystem *Life =
      GetGameInstance()->GetSubsystem<UAxiomPersonalLifeSubsystem>();
  if (Life) {
    Life->InitiateSleep(Hours);
  }
}

void APlayerHomeActor::CheckMail() {
  UE_LOG(LogTemp, Log, TEXT("Home: Checking mailbox for physical deliveries."));
}

void APlayerHomeActor::Interact() {
  UE_LOG(LogTemp, Log,
         TEXT("Home: Entering safe zone. Wanted level decay speed doubled."));
}
