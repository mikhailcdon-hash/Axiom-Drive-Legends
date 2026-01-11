#include "System/AxiomWorldEventSubsystem.h"
#include "System/AxiomNewsSubsystem.h"

void UAxiomWorldEventSubsystem::TriggerEvent(FWorldEventData Event) {
  ActiveEvents.Add(Event);
  UE_LOG(LogTemp, Warning, TEXT("WorldEvents: %s started!"), *Event.EventName);

  UAxiomNewsSubsystem *News = GetWorld()->GetSubsystem<UAxiomNewsSubsystem>();
  if (News) {
    News->BroadcastMajorEvent(Event.EventName, "Global", 0.5f);
  }
}

void UAxiomWorldEventSubsystem::SimulateAmbientEvents() {
  float RandValue = FMath::FRand();

  if (RandValue < 0.05f) {
    UE_LOG(LogTemp, Log,
           TEXT("WorldEvents: Random traffic accident simulated nearby."));
  } else if (RandValue < 0.10f) {
    UE_LOG(LogTemp, Log,
           TEXT("WorldEvents: Police performing a routine traffic stop on an "
                "NPC."));
  } else if (RandValue < 0.15f) {
    UE_LOG(LogTemp, Log,
           TEXT("WorldEvents: Vehicle breakdown on the shoulder. NPC calling "
                "for help."));
  } else if (RandValue < 0.18f) {
    UE_LOG(
        LogTemp, Log,
        TEXT("WorldEvents: Heated argument between two NPCs in the street."));
  } else if (RandValue < 0.20f) {
    UE_LOG(LogTemp, Log,
           TEXT("WorldEvents: Street performer attracting a small crowd for a "
                "street race."));
  }
}
