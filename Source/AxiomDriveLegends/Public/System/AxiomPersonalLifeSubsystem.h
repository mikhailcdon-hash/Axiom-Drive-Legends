#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "AxiomPersonalLifeSubsystem.generated.h"

/**
 * Manages player-centric systems: housing, bills, mail, and physical needs.
 */
UCLASS()
class AXIOMDRIVELEGENDS_API UAxiomPersonalLifeSubsystem
    : public UGameInstanceSubsystem {
  GENERATED_BODY()

public:
  /** Processes monthly/weekly bills */
  void ProcessBills();

  /** Triggers the sleep cycle (fades out, passes time, clears heat) */
  void InitiateSleep(float Hours);

  /** Adds a new piece of mail to the inbox */
  void ReceiveMail(FString From, FString Subject, FString Body);

protected:
  UPROPERTY()
  TArray<FString> MailInbox;
};
