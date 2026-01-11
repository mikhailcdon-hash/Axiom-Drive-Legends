#include "UI/ClothingStoreWidget.h"
#include "Characters/AxiomCharacter.h"
#include "System/AxiomGameInstance.h"
#include "World/ClothingStore.h"

void UClothingStoreWidget::InitializeStore(AClothingStore *Store) {
  if (!Store)
    return;

  CurrentStore = Store;
  OnInventoryPopulated(Store->GetStock());
}

void UClothingStoreWidget::PurchaseItem(FClothingItem Item) {
  if (!CurrentStore)
    return;

  UAxiomGameInstance *GI = Cast<UAxiomGameInstance>(GetGameInstance());
  if (!GI)
    return;

  float Price = CurrentStore->GetItemPrice(Item);

  if (GI->GetFunds() >= Price) {
    GI->AddFunds(-Price);
    UE_LOG(LogTemp, Log, TEXT("ClothingStore: Purchased %s for %.2f AXD"),
           *Item.ItemName, Price);

    // Equip immediately in changing room
    PreviewItem(Item);

    OnPurchaseFeedback(true, "Purchase Successful!");
  } else {
    UE_LOG(LogTemp, Warning, TEXT("ClothingStore: Insufficient funds for %s"),
           *Item.ItemName);
    OnPurchaseFeedback(false, "Insufficient Funds!");
  }
}

void UClothingStoreWidget::PreviewItem(FClothingItem Item) {
  APlayerController *PC = GetOwningPlayer();
  if (!PC)
    return;

  AAxiomCharacter *Character = Cast<AAxiomCharacter>(PC->GetPawn());
  if (!Character)
    return;

  UE_LOG(LogTemp, Log, TEXT("ClothingStore: Previewing %s on character"),
         *Item.ItemName);

  // In a real implementation:
  // Character->EquipClothingItem(Item);
  // This would swap skeletal mesh parts or apply Substrate material overrides
}
