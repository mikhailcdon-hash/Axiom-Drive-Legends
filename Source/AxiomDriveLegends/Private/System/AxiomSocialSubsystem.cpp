#include "System/AxiomSocialSubsystem.h"
#include "Kismet/GameplayStatics.h"
#include "System/AxiomNewsSubsystem.h"

void UAxiomSocialSubsystem::RecordInteraction(FString ActorID,
                                              float RelationshipDelta) {
  float &Score = GlobalRelationshipMap.FindOrAdd(ActorID);
  Score = FMath::Clamp(Score + RelationshipDelta, -1.0f, 1.0f);

  UE_LOG(LogTemp, Log, TEXT("SocialWeb: Relationship with %s is now %f"),
         *ActorID, Score);
}

void UAxiomSocialSubsystem::HandleWitnesses(AActor *CrimeActor,
                                            FString CrimeType) {
  // Logic: Find nearby NPCs with line of sight
  TArray<AActor *> NearbyNPCs;
  UGameplayStatics::GetAllActorsOfClass(
      GetWorld(), AActor::StaticClass(),
      NearbyNPCs); // In real use, use sphere overlap

  int32 WitnessCount = 0;
  for (AActor *NPC : NearbyNPCs) {
    // Mock check for "NPC" status
    if (NPC->GetName().Contains("NPC")) {
      WitnessCount++;
    }
  }

  if (WitnessCount > 0) {
    FString Rumor = FString::Printf(
        TEXT("%d citizens witnessed a %s! Rumors are spreading."), WitnessCount,
        *CrimeType);
    RecordSocialEvent(Rumor);
  }
}

void UAxiomSocialSubsystem::RecordSocialEvent(FString RumorDescription) {
  UAxiomNewsSubsystem *News = GetWorld()->GetSubsystem<UAxiomNewsSubsystem>();
  if (News) {
    News->BroadcastMajorEvent(RumorDescription, "General", 0.1f);
  }
}
