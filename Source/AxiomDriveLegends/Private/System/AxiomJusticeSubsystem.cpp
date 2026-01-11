#include "System/AxiomJusticeSubsystem.h"
#include "System/AxiomGameInstance.h"

void UAxiomJusticeSubsystem::ScheduleTrial(TArray<FString> Charges,
                                           float DaysInFuture) {
  CriminalRecord.Append(Charges);
  UE_LOG(LogTemp, Error,
         TEXT("Justice: Trial scheduled for %f days. Charges: %d"),
         DaysInFuture, Charges.Num());
}

bool UAxiomJusticeSubsystem::AttemptCorruption(float BribeAmount) {
  if (BribeAmount > 5000.0f) {
    CriminalRecord.Empty(); // Records "lost"
    UE_LOG(LogTemp, Warning,
           TEXT("Justice: Records expunged through 'Alternative Channels'."));
    return true;
  }
  return false;
}

bool UAxiomJusticeSubsystem::HasDisqualifyingRecord() const {
  return CriminalRecord.Num() > 5;
}
