#include "System/AxiomEconomySubsystem.h"

EBusinessState
UAxiomEconomySubsystem::GetBusinessState(FName BusinessID) const {
  if (BusinessStates.Contains(BusinessID)) {
    return BusinessStates[BusinessID];
  }
  return EBusinessState::Open;
}

void UAxiomEconomySubsystem::SetBusinessState(FName BusinessID,
                                              EBusinessState NewState) {
  BusinessStates.Add(BusinessID, NewState);
  UE_LOG(LogTemp, Warning, TEXT("Economy: Business %s state changed to %d"),
         *BusinessID.ToString(), (uint8)NewState);
}

void UAxiomEconomySubsystem::TriggerSupplyShortage(FString ResourceType,
                                                   float Duration) {
  ResourcePriceMultipliers.Add(ResourceType, 2.0f); // Double prices
  UE_LOG(LogTemp, Warning,
         TEXT("Economy: Supply shortage detected for %s! Prices spiked."),
         *ResourceType);
}
