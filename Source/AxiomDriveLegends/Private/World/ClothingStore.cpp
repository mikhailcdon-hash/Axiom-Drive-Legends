#include "World/ClothingStore.h"
#include "Blueprint/UserWidget.h"
#include "Characters/AxiomCharacter.h"
#include "System/AxiomGameInstance.h"

AClothingStore::AClothingStore() { PrimaryActorTick.bCanEverTick = false; }

void AClothingStore::BeginPlay() {
  Super::BeginPlay();

  // Set markup based on store type
  switch (StoreType) {
  case EStoreType::HauteCouture:
    BaseMarkup = 5.0f; // 500% Markup for luxury
    break;
  case EStoreType::ScrapThreads:
    BaseMarkup = 0.5f; // 50% Price for rugged gear
    break;
  case EStoreType::HypeHub:
  default:
    BaseMarkup = 1.0f;
    break;
  }
}

void AClothingStore::Interact_Implementation(AActor *Interactor) {
  if (AAxiomCharacter *Character = Cast<AAxiomCharacter>(Interactor)) {
    OpenStoreUI(Character);
  }
}

FText AClothingStore::GetInteractText_Implementation() {
  FString StoreName;
  switch (StoreType) {
  case EStoreType::HypeHub:
    StoreName = "The Hype Hub";
    break;
  case EStoreType::HauteCouture:
    StoreName = "Haute Couture";
    break;
  case EStoreType::ScrapThreads:
    StoreName = "Scrap Threads";
    break;
  }
  return FText::FromString(FString::Printf(TEXT("Enter %s"), *StoreName));
}

TArray<FClothingItem> AClothingStore::GetStock() const {
  if (!GlobalInventory)
    return ManualInventory;

  TArray<FClothingItem> Stock;
  switch (StoreType) {
  case EStoreType::HauteCouture:
    Stock = GlobalInventory->GetLuxuryItems();
    break;
  case EStoreType::ScrapThreads:
    Stock = GlobalInventory->GetRuggedItems();
    break;
  case EStoreType::HypeHub:
    // Hype Hub has everything except strictly luxury/rugged specialty
    for (const FClothingItem &Item : GlobalInventory->ClothingItems) {
      if (!Item.bIsLuxury && !Item.bIsRugged) {
        Stock.Add(Item);
      }
    }
    break;
  }
  return Stock;
}

float AClothingStore::GetItemPrice(const FClothingItem &Item) const {
  return Item.PriceAXD * BaseMarkup;
}

void AClothingStore::OpenStoreUI(AAxiomCharacter *Character) {
  UE_LOG(LogTemp, Log,
         TEXT("ClothingStore: Opening Virtual Changing Room for %s"),
         *Character->GetName());

  // Mock UI opening logic
  // In a real implementation, we would create a widget and add it to the
  // viewport Character->GetAxiomPlayerController()->ShowClothingMenu(this);
}
