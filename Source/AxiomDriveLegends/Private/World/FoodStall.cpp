#include "World/FoodStall.h"
#include "Characters/AxiomCharacter.h"
#include "System/AxiomGameInstance.h"
#include "System/VitalsComponent.h"

AFoodStall::AFoodStall() {
  StoreType = EStoreType::HypeHub; // Default mapping
}

FText AFoodStall::GetInteractText_Implementation() {
  return FText::FromString(FString::Printf(TEXT("Eat at %s"), *StallBrandName));
}

void AFoodStall::PurchaseAndConsume(FString MenuItemName, float AXDCost,
                                    float HungerRestored,
                                    float ThirstRestored) {
  APlayerController *PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
  if (!PC)
    return;

  AAxiomCharacter *Character = Cast<AAxiomCharacter>(PC->GetPawn());
  UAxiomGameInstance *GI = Cast<UAxiomGameInstance>(GetGameInstance());

  if (Character && GI && GI->GetFunds() >= AXDCost) {
    GI->AddFunds(-AXDCost);

    if (UVitalsComponent *Vitals =
            Character->FindComponentByClass<UVitalsComponent>()) {
      Vitals->AdjustHunger(
          -HungerRestored); // Assuming hunger increases; restore means decrease
      Vitals->AdjustThirst(-ThirstRestored);
      UE_LOG(LogTemp, Log,
             TEXT("FOOD: Consumed %s from %s. Replenished vitals."),
             *MenuItemName, *StallBrandName);
    }
  } else {
    UE_LOG(LogTemp, Warning,
           TEXT("FOOD: Insufficient funds or character not found for %s"),
           *MenuItemName);
  }
}
