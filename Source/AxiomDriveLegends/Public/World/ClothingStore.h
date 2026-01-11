#pragma once

// clang-format off
#include "CoreMinimal.h"
#include "Data/ClothingDataAsset.h"
#include "GameFramework/Actor.h"
#include "World/InteractableInterface.h"
#include "ClothingStore.generated.h"
// clang-format on

UENUM(BlueprintType)
enum class EStoreType : uint8 {
  HypeHub,      // Modern street-wear (Standard Pricing)
  HauteCouture, // High-end fashion (Luxury Multiplier)
  ScrapThreads  // Rugged/Wasteland gear (Discounted/Rugged)
};

UCLASS()
class AXIOMDRIVELEGENDS_API AClothingStore : public AActor,
                                             public IInteractableInterface {
  GENERATED_BODY()

public:
  AClothingStore();

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Store")
  EStoreType StoreType = EStoreType::HypeHub;

  /** Global data asset containing all possible items */
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Store")
  UClothingDataAsset *GlobalInventory;

  /** Store-specific items if not using global filtering */
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Store")
  TArray<FClothingItem> ManualInventory;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Store")
  float BaseMarkup = 1.0f;

  // IInteractableInterface
  virtual void Interact_Implementation(AActor *Interactor) override;
  virtual FText GetInteractText_Implementation() override;

  UFUNCTION(BlueprintCallable, Category = "Store")
  TArray<FClothingItem> GetStock() const;

  UFUNCTION(BlueprintCallable, Category = "Store")
  float GetItemPrice(const FClothingItem &Item) const;

protected:
  virtual void BeginPlay() override;

private:
  void OpenStoreUI(class AAxiomCharacter *Character);
};
