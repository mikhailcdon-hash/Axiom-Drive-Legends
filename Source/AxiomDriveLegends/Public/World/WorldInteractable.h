#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WorldInteractable.generated.h"

UENUM(BlueprintType)
enum class EInteractableType : uint8 { Plant, Storefront, VehiclePart };

/**
 * Base class for world items that NPCs can interact with and which maintain
 * persistent states.
 */
UCLASS()
class AXIOMDRIVELEGENDS_API AWorldInteractable : public AActor {
  GENERATED_BODY()

public:
  AWorldInteractable();

  /** NPC interaction function */
  UFUNCTION(BlueprintCallable, Category = "World|Interaction")
  virtual void PerformInteraction(AActor *Interactor);

  /** Persistence logic */
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "World|State")
  bool bIsMaintained = false;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "World|State")
  EInteractableType ItemType = EInteractableType::Plant;

protected:
  virtual void BeginPlay() override;
};
