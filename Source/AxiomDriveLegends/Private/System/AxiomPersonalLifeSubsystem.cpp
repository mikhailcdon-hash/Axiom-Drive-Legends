#include "System/AxiomPersonalLifeSubsystem.h"
#include "System/AxiomGameInstance.h"

void UAxiomPersonalLifeSubsystem::ProcessBills() {
  UAxiomGameInstance *GI = Cast<UAxiomGameInstance>(GetGameInstance());
  if (GI) {
    float TotalRent = 500.0f;
    float Utilities = 125.0f;

    if (GI->RemoveFunds(TotalRent + Utilities)) {
      UE_LOG(LogTemp, Warning,
             TEXT("PersonalLife: Rent & Utilities paid (%.2f AXD)."),
             TotalRent + Utilities);
    } else {
      UE_LOG(LogTemp, Error,
             TEXT("PersonalLife: OVERDUE BILLS! Internet/Power access "
                  "restricted in safehouse."));
    }
  }
}

void UAxiomPersonalLifeSubsystem::InitiateSleep(float Hours) {
  UAxiomGameInstance *GI = Cast<UAxiomGameInstance>(GetGameInstance());
  if (GI) {
    float HeatDecay = Hours * 0.1f;
    GI->StreetHeat = FMath::Clamp(GI->StreetHeat - HeatDecay, 0.0f, 1.0f);
    UE_LOG(
        LogTemp, Warning,
        TEXT(
            "PersonalLife: Slept for %.1f hours. Street Heat reduced by %.2f."),
        Hours, HeatDecay);
  }
}

void UAxiomPersonalLifeSubsystem::ReceiveMail(FString From, FString Subject,
                                              FString Body) {
  FString MailEntry =
      FString::Printf(TEXT("[%s] %s: %s"), *From, *Subject, *Body);
  MailInbox.Add(MailEntry);
  UE_LOG(LogTemp, Warning, TEXT("PersonalLife: NEW MAIL RECEIVED from %s"),
         *From);
}
