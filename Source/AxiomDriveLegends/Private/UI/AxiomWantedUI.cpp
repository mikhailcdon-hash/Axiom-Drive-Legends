#include "UI/AxiomWantedUI.h"
#include "Kismet/GameplayStatics.h"
#include "System/AxiomPoliceSubsystem.h"

FText UAxiomWantedUI::GetWantedTierText() const {
  UAxiomPoliceSubsystem *Police = UGameplayStatics::GetGameInstance(this)
                                      ->GetSubsystem<UAxiomPoliceSubsystem>();
  if (!Police)
    return FText::GetEmpty();

  switch (Police->CurrentWantedLevel) {
  case EWantedLevel::L1_Warning:
    return FText::FromString(TEXT("L1"));
  case EWantedLevel::L2_Citation:
    return FText::FromString(TEXT("L2"));
  case EWantedLevel::S1_HighRisk:
    return FText::FromString(TEXT("S1"));
  case EWantedLevel::S2_Tactical:
    return FText::FromString(TEXT("S2"));
  case EWantedLevel::F_Lockdown:
    return FText::FromString(TEXT("F"));
  case EWantedLevel::X_NationalEmergency:
    return FText::FromString(TEXT("X"));
  default:
    return FText::GetEmpty();
  }
}

FLinearColor UAxiomWantedUI::GetTierColor() const {
  UAxiomPoliceSubsystem *Police = UGameplayStatics::GetGameInstance(this)
                                      ->GetSubsystem<UAxiomPoliceSubsystem>();
  if (!Police)
    return FLinearColor::White;

  switch (Police->CurrentWantedLevel) {
  case EWantedLevel::L1_Warning:
    return FLinearColor::Yellow;
  case EWantedLevel::L2_Citation:
    return FLinearColor::Orange;
  case EWantedLevel::S1_HighRisk:
  case EWantedLevel::S2_Tactical:
    return FLinearColor::Red;
  case EWantedLevel::F_Lockdown:
  case EWantedLevel::X_NationalEmergency:
    return FLinearColor(0.5f, 0.0f, 1.0f); // Purple for extreme heat
  default:
    return FLinearColor::White;
  }
}

FText UAxiomWantedUI::GetEscalationReasonText() const {
  UAxiomPoliceSubsystem *Police = UGameplayStatics::GetGameInstance(this)
                                      ->GetSubsystem<UAxiomPoliceSubsystem>();
  return Police ? FText::FromString(Police->ActiveEscalationReason)
                : FText::GetEmpty();
}

bool UAxiomWantedUI::IsWanted() const {
  UAxiomPoliceSubsystem *Police = UGameplayStatics::GetGameInstance(this)
                                      ->GetSubsystem<UAxiomPoliceSubsystem>();
  return Police && Police->CurrentWantedLevel != EWantedLevel::None;
}
