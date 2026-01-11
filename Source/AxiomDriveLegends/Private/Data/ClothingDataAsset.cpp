#include "Data/ClothingDataAsset.h"

TArray<FClothingItem>
UClothingDataAsset::GetItemsByCategory(EClothingCategory Category) const {
  TArray<FClothingItem> FilteredItems;

  for (const FClothingItem &Item : ClothingItems) {
    if (Item.Category == Category) {
      FilteredItems.Add(Item);
    }
  }

  return FilteredItems;
}

TArray<FClothingItem> UClothingDataAsset::GetLuxuryItems() const {
  TArray<FClothingItem> LuxuryItems;

  for (const FClothingItem &Item : ClothingItems) {
    if (Item.bIsLuxury) {
      LuxuryItems.Add(Item);
    }
  }

  return LuxuryItems;
}

TArray<FClothingItem> UClothingDataAsset::GetRuggedItems() const {
  TArray<FClothingItem> RuggedItems;

  for (const FClothingItem &Item : ClothingItems) {
    if (Item.bIsRugged) {
      RuggedItems.Add(Item);
    }
  }

  return RuggedItems;
}
