#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "AxiomCrimeAppSubsystem.generated.h"

USTRUCT(BlueprintType)
struct FCrimeReport {
  GENERATED_BODY()

  UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
  FString NPCName;

  UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
  FString CrimeType;

  UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
  float TimeStamp;
};

/**
 * Subsystem managing the Crime App news feed and NPC arrest status.
 */
UCLASS()
class AXIOMDRIVELEGENDS_API UAxiomCrimeAppSubsystem
    : public UGameInstanceSubsystem {
  GENERATED_BODY()

public:
  /** Reports an NPC crime to the news feed */
  UFUNCTION(BlueprintCallable, Category = "CrimeApp")
  void ReportNPCCrime(FString NPCName, FString CrimeType);

protected:
  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "CrimeApp")
  TArray<FCrimeReport> RecentCrimes;
};
