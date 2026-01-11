#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "System/AxiomGameInstance.h"
#include "BlackMarketDealer.generated.h"

UCLASS()
class AXIOMDRIVELEGENDS_API ABlackMarketDealer : public AActor {
  GENERATED_BODY()

public:
  ABlackMarketDealer();

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Black Market")
  bool bIsDiscovered = false;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Black Market")
  float HeatTolerance = 50.0f; // Mock Heat Value

  UFUNCTION(BlueprintCallable, Category = "Black Market")
  void Interact(UAxiomGameInstance *GameInstance);

  UFUNCTION(BlueprintCallable, Category = "Black Market")
  void SellMilitaryHardware(UAxiomGameInstance *GameInstance, FName AssetID);

protected:
  virtual void BeginPlay() override;
};
