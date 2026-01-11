#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "System/AxiomGameInstance.h"
#include "PawnShop.generated.h"

UENUM(BlueprintType)
enum class EStolenItemType : uint8 { CarPart, Footage, Weapon };

UCLASS()
class AXIOMDRIVELEGENDS_API APawnShop : public AActor {
  GENERATED_BODY()

public:
  APawnShop();

  UFUNCTION(BlueprintCallable, Category = "Pawn Shop")
  void SellItem(EStolenItemType Item, float BaseValue, UAxiomGameInstance *GI);

  UFUNCTION(BlueprintCallable, Category = "Pawn Shop")
  void SellLicensePlate(FString PlateNumber, bool bIsLegendary,
                        UAxiomGameInstance *GI);

  UFUNCTION(BlueprintCallable, Category = "Pawn Shop")
  void EvaluateItemWithAI(EStolenItemType Item, float BaseValue);

  UFUNCTION(BlueprintCallable, Category = "Pawn Shop")
  void Interact();

protected:
  virtual void BeginPlay() override;
};
