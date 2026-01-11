#include "System/AxiomCrimeAppSubsystem.h"
#include "Kismet/GameplayStatics.h"

void UAxiomCrimeAppSubsystem::ReportNPCCrime(FString NPCName,
                                             FString CrimeType) {
  FCrimeReport NewReport;
  NewReport.NPCName = NPCName;
  NewReport.CrimeType = CrimeType;
  NewReport.TimeStamp = UGameplayStatics::GetTimeSeconds(GetWorld());

  RecentCrimes.Add(NewReport);

  if (RecentCrimes.Num() > 50) {
    RecentCrimes.RemoveAt(0);
  }

  UE_LOG(LogTemp, Warning, TEXT("CrimeApp: NEWS FLASH! %s committed %s!"),
         *NPCName, *CrimeType);
}
