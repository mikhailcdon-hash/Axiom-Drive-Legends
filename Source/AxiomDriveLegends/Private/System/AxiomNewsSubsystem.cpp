#include "System/AxiomNewsSubsystem.h"
#include "Kismet/GameplayStatics.h"
#include "System/AxiomGameInstance.h"
#include "System/AxiomWorldMemorySubsystem.h"

void UAxiomNewsSubsystem::Initialize(FSubsystemCollectionBase &Collection) {
  Super::Initialize(Collection);
  UE_LOG(LogTemp, Log,
         TEXT("News Subsystem Initialized. Monitoring World Events."));
}

void UAxiomNewsSubsystem::BroadcastMajorEvent(FString EventDescription,
                                              FName DistrictID,
                                              float Severity) {
  UE_LOG(LogTemp, Warning, TEXT("[NEWS HEADLINE]: %s in %s!"),
         *EventDescription, *DistrictID.ToString());

  // In a real implementation, we would append this to the UAxiomSaveGame's
  // EventHistory. For now, we simulate the influence on district heat.
  InfluenceDistrictReputation(DistrictID, Severity * 10.0f);
}

TArray<FString> UAxiomNewsSubsystem::GetRecentHeadlines(FName DistrictID) {
  TArray<FString> Headlines;

  UAxiomWorldMemorySubsystem *Memory =
      GetWorld()->GetSubsystem<UAxiomWorldMemorySubsystem>();
  if (Memory) {
    float CrimeLevel = Memory->GetDistrictCrimeLevel(DistrictID);
    if (CrimeLevel > 0.8f) {
      Headlines.Add(FString::Printf(
          TEXT(
              "URGENT: %s under martial law as crime reaches critical levels."),
          *DistrictID.ToString()));
    } else if (CrimeLevel > 0.4f) {
      Headlines.Add(FString::Printf(
          TEXT("Police increase presence in %s following wave of incidents."),
          *DistrictID.ToString()));
    } else {
      Headlines.Add(FString::Printf(
          TEXT("%s remains stable. Local council praises safety measures."),
          *DistrictID.ToString()));
    }
  }

  Headlines.Add(TEXT("Local businesses report record profits."));
  return Headlines;
}

void UAxiomNewsSubsystem::InfluenceDistrictReputation(FName DistrictID,
                                                      float Delta) {
  // This would update UAxiomSaveGame::DistrictHeat
  UE_LOG(LogTemp, Log, TEXT("District %s reputation changed by %f."),
         *DistrictID.ToString(), Delta);
}
