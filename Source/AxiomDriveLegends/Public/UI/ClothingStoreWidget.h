#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Data/ClothingDataAsset.h"
#include "ClothingStoreWidget.generated.h"

UCLASS()
class AXIOMDRIVELEGENDS_API UClothingStoreWidget : public UUserWidget {
  GENERATED_BODY()

public:
  UPROPERTY(BlueprintReadOnly, Category = "Store")
  class AClothingStore *CurrentStore;

  UFUNCTION(BlueprintCallable, Category = "Store")
  void InitializeStore(class AClothingStore *Store);

  UFUNCTION(BlueprintCallable, Category = "Store")
  void PurchaseItem(FClothingItem Item);

  /** Preview item on the character in the changing room */
  UFUNCTION(BlueprintCallable, Category = "Store")
  void PreviewItem(FClothingItem Item);

protected:
  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Store")
  TSubclassOf<class UUserWidget> ItemEntryClass;

  UFUNCTION(BlueprintImplementableEvent, Category = "Store")
  void OnInventoryPopulated(const TArray<FClothingItem> &Items);

  UFUNCTION(BlueprintImplementableEvent, Category = "Store")
  void OnPurchaseFeedback(bool bSuccess, const FString &Message);
};
