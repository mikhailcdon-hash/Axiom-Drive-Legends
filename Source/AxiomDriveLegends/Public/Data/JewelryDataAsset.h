#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "JewelryDataAsset.generated.h"

UENUM(BlueprintType)
enum class EJewelrySlot : uint8 {
  Watch_Left,
  Watch_Right,
  Ring_Left_Index,
  Ring_Right_Index,
  Chain_Neck,
  Bracelet_Left,
  Bracelet_Right
};

USTRUCT(BlueprintType)
struct FJewelryItem {
  GENERATED_BODY()

  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Jewelry")
  FString ItemName;

  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Jewelry")
  EJewelrySlot Slot;

  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Jewelry")
  float PriceAXD = 500.0f;

  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Jewelry")
  TSoftObjectPtr<UStaticMesh> JewelryMesh;

  /** Substrate material parameters for refractive diamonds/gold */
  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Jewelry")
  float CaratWeight = 1.0f;

  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Jewelry")
  FLinearColor MetalTint = FLinearColor(1.0f, 0.85f, 0.5f); // Gold default
};

/**
 * Data asset for high-fidelity jewelry items.
 */
UCLASS()
class AXIOMDRIVELEGENDS_API UJewelryDataAsset : public UDataAsset {
  GENERATED_BODY()

public:
  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Jewelry")
  TArray<FJewelryItem> JewelryItems;
};
