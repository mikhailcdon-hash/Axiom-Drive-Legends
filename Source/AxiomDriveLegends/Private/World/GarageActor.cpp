#include "World/GarageActor.h"
#include "Kismet/GameplayStatics.h"

AGarageActor::AGarageActor() { PrimaryActorTick.bCanEverTick = false; }

void AGarageActor::BeginPlay() {
  Super::BeginPlay();
  GarageSubsystem = UGameplayStatics::GetGameInstance(this)
                        ->GetSubsystem<UAxiomGarageSubsystem>();
}

void AGarageActor::Interact() {
  if (!GarageSubsystem)
    return;

  FGarageData Data = GarageSubsystem->GetGarageData(GarageID);
  if (Data.bIsOwned) {
    OnGarageEnter();
    UE_LOG(LogTemp, Log, TEXT("Garage: Player entering owned garage %s"),
           *GarageID.ToString());
  } else {
    // Trigger purchase prompt
    UE_LOG(LogTemp, Warning,
           TEXT("Garage: Garage %s is for sale! Price: %.2f AXD"),
           *GarageID.ToString(), Data.PurchasePrice);
  }
}

bool AGarageActor::CanPlayerEnter() const {
  if (!GarageSubsystem)
    return false;
  return GarageSubsystem->GetGarageData(GarageID).bIsOwned;
}
