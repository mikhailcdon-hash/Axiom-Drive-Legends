#include "World/MilitaryZoneTrigger.h"
#include "Components/BoxComponent.h"
#include "System/AxiomMilitarySubsystem.h"

AMilitaryZoneTrigger::AMilitaryZoneTrigger() {
  CollisionComponent =
      CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionComponent"));
  RootComponent = CollisionComponent;

  CollisionComponent->SetCollisionProfileName(TEXT("Trigger"));
}

void AMilitaryZoneTrigger::BeginPlay() {
  Super::BeginPlay();
  CollisionComponent->OnComponentBeginOverlap.AddDynamic(
      this, &AMilitaryZoneTrigger::OnOverlapBegin);
}

void AMilitaryZoneTrigger::OnOverlapBegin(UPrimitiveComponent *OverlappedComp,
                                          AActor *OtherActor,
                                          UPrimitiveComponent *OtherComp,
                                          int32 OtherBodyIndex, bool bFromSweep,
                                          const FHitResult &SweepResult) {
  if (OtherActor && OtherActor->IsPlayerControlled()) {
    UAxiomMilitarySubsystem *Military =
        GetWorld()->GetSubsystem<UAxiomMilitarySubsystem>();
    if (Military) {
      if (bIsTheftZone) {
        Military->ReportTheft(OtherActor, AssetID);
      } else {
        Military->ReportTrespassing(OtherActor);
      }
    }
  }
}
