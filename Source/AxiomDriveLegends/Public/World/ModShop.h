#pragma once

#include "CoreMinimal.h"
#include "Data/VehicleRarityData.h"
#include "GameFramework/Actor.h"
#include "Vehicles/VehiclePartComponent.h"
#include "ModShop.generated.h"

UENUM(BlueprintType)
enum class EShopType : uint8 { NeonGarage, PlatinumCustoms, ScrapAndLift };

UCLASS()
class AXIOMDRIVELEGENDS_API AModShop : public AActor {
  GENERATED_BODY()

public:
  AModShop();

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Shop Info")
  EShopType ShopType = EShopType::NeonGarage;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Shop Info")
  FString ShopOwnerSocialID;

  /** Checks if this specific shop sells this part for this car personality */
  UFUNCTION(BlueprintCallable, Category = "Shop Logic")
  bool IsPartAvailable(EVehiclePartType PartType, EBrandPersonality Brand);

  UFUNCTION(BlueprintCallable, Category = "Shop Logic")
  FString GetShopWelcomeMessage() const;

protected:
  virtual void BeginPlay() override;
};
