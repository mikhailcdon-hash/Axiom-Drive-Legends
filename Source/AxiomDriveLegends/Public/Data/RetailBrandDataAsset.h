#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "RetailBrandDataAsset.generated.h"

UENUM(BlueprintType)
enum class ERetailTier : uint8 {
  Budget,   // Standard/Low markup
  MidRange, // Typical mall pricing
  Premium,  // High-end retail
  Luxury    // "Axiom Jewels" level extreme markup
};

USTRUCT(BlueprintType)
struct FStorefrontConfig {
  GENERATED_BODY()

  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Retail")
  FString BrandName;

  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Retail")
  ERetailTier Tier = ERetailTier::MidRange;

  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Retail")
  TSoftObjectPtr<UMaterialInterface> InteriorMaterialOverride;

  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Retail")
  TSoftObjectPtr<UStaticMesh> SignMesh;

  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Retail")
  FLinearColor BrandColor = FLinearColor::White;

  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Retail")
  float PriceMultiplier = 1.0f;
};

/**
 * Data asset containing the various retail brands available in the malls.
 */
UCLASS()
class AXIOMDRIVELEGENDS_API URetailBrandDataAsset : public UDataAsset {
  GENERATED_BODY()

public:
  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Retail")
  TArray<FStorefrontConfig> Brands;

  UFUNCTION(BlueprintCallable, Category = "Retail")
  FStorefrontConfig GetBrandByName(const FString &Name) const;
};
