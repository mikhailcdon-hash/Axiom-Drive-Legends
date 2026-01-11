#include "UI/AxiomPhoneComponent.h"
#include "Kismet/GameplayStatics.h"
#include "System/AxiomGameInstance.h"
#include "System/AxiomMilitarySubsystem.h"

UAxiomPhoneComponent::UAxiomPhoneComponent() {
  PrimaryActorTick.bCanEverTick = false;
}

void UAxiomPhoneComponent::SaveContact(FString Name, FString ID) {
  SavedContacts.Add(Name, ID);
  UE_LOG(LogTemp, Log, TEXT("Phone: Saved contact %s (ID: %s)"), *Name, *ID);
}

void UAxiomPhoneComponent::CallService(EPhoneService Service) {
  UAxiomMilitarySubsystem *Military =
      GetWorld()->GetSubsystem<UAxiomMilitarySubsystem>();
  if (Military && Military->IsInActiveMilitaryPursuit()) {
    UE_LOG(
        LogTemp, Error,
        TEXT("Phone: SYSTEM BLOCKED BY MILITARY JAMMING! Services offline."));
    return;
  }

  ProcessServiceRequest(Service);
}

void UAxiomPhoneComponent::ProcessServiceRequest(EPhoneService Service) {
  UAxiomGameInstance *GI =
      Cast<UAxiomGameInstance>(UGameplayStatics::GetGameInstance(this));
  if (!GI)
    return;

  float Fee = 0.0f;
  FString ActionLog;

  switch (Service) {
  case EPhoneService::FuelDelivery:
    Fee = FuelFee;
    ActionLog = TEXT("Fuel truck dispatched to your location!");
    // Logic: Replenish fuel variable
    break;
  case EPhoneService::FoodDelivery:
    Fee = FoodFee;
    ActionLog = TEXT("Food arriving. Stamina buff applied!");
    // Logic: Apply temporary buff
    break;
  case EPhoneService::EmergencyRoadside:
    Fee = 250.0f;
    ActionLog = TEXT("Tow truck on the way!");
    break;
  case EPhoneService::MedicalAssistance:
    Fee = 500.0f;
    ActionLog = TEXT("Ambulance notified.");
    break;
  case EPhoneService::AIAnalysis:
    Fee = 75.0f;
    ActionLog = TEXT("AI analysis request sent via secure relay...");
    // Logic: Call UAxiomAISubsystem::RequestAnalysis
    break;
  }

  if (GI->GetFunds() >= Fee) {
    GI->AddFunds(-Fee);
    UE_LOG(LogTemp, Log, TEXT("Phone Service: %s (-%.2f AXD)"), *ActionLog,
           Fee);
  } else {
    UE_LOG(LogTemp, Warning, TEXT("Phone Service: Insufficient AXD for %s!"),
           *ActionLog);
  }
}
