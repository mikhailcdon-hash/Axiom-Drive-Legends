#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "ClothingDataAsset.generated.h"

UENUM(BlueprintType)
enum class EClothingCategory : uint8 {
  Shirt,
  Pants,
  Jacket,
  Shoes,
  Accessory,
  FullOutfit
};

USTRUCT(BlueprintType)
struct FClothingItem {
  GENERATED_BODY()

  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Clothing")
  FString ItemName;

  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Clothing")
  EClothingCategory Category;

  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Clothing")
  float PriceAXD = 50.0f;

  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Clothing")
  FString Description;

  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Clothing")
  TSoftObjectPtr<USkeletalMesh> ClothingMesh;

  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Clothing")
  bool bIsLuxury = false;

  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Clothing")
  bool bIsRugged = false;
};

UCLASS(BlueprintType)
class AXIOMDRIVELEGENDS_API UClothingDataAsset : public UDataAsset {
  GENERATED_BODY()

public:
  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Clothing")
  TArray<FClothingItem> ClothingItems;

  UFUNCTION(BlueprintCallable, Category = "Clothing")
  TArray<FClothingItem> GetItemsByCategory(EClothingCategory Category) const;

  UFUNCTION(BlueprintCallable, Category = "Clothing")
  TArray<FClothingItem> GetLuxuryItems() const;

  UFUNCTION(BlueprintCallable, Category = "Clothing")
  TArray<FClothingItem> GetRuggedItems() const;
};
