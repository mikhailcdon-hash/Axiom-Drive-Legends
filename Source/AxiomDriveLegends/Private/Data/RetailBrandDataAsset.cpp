#include "Data/RetailBrandDataAsset.h"

FStorefrontConfig
URetailBrandDataAsset::GetBrandByName(const FString &Name) const {
  for (const FStorefrontConfig &Config : Brands) {
    if (Config.BrandName.Equals(Name, ESearchCase::IgnoreCase)) {
      return Config;
    }
  }
  return FStorefrontConfig();
}
