#pragma once

#include "CoreMinimal.h"
#include "World/ClothingStore.h"
#include "FoodStall.generated.h"

/**
 * Procedural food stall that modifies player vitals.
 */
UCLASS()
class AXIOMDRIVELEGENDS_API AFoodStall : public AClothingStore {
  GENERATED_BODY()

public:
  AFoodStall();

  /** Consuming food at this stall */
  UFUNCTION(BlueprintCallable, Category = "Food")
  void PurchaseAndConsume(FString MenuItemName, float AXDCost,
                          float HungerRestored, float ThirstRestored);

  // Reuse interact logic from ClothingStore base
  virtual FText GetInteractText_Implementation() override;

protected:
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Food")
  FString StallBrandName = "Bustlong Burgers";
};
