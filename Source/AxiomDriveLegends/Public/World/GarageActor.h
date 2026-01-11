#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "System/AxiomGarageSubsystem.h"
#include "World/WorldInteractable.h"
#include "GarageActor.generated.h"

/**
 * Actor representing a garage in the world.
 * Interaction opens the garage door or the management UI.
 */
UCLASS()
class AXIOMDRIVELEGENDS_API AGarageActor : public AActor {
  GENERATED_BODY()

public:
  AGarageActor();

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Garage")
  FName GarageID;

  /** Opens the garage menu */
  UFUNCTION(BlueprintCallable, Category = "Garage")
  void Interact();

  /** Checks if the player can enter (ownership) */
  UFUNCTION(BlueprintPure, Category = "Garage")
  bool CanPlayerEnter() const;

protected:
  virtual void BeginPlay() override;

  /** Blueprint event to trigger visual door opening */
  UFUNCTION(BlueprintImplementableEvent, Category = "Garage")
  void OnGarageEnter();

private:
  UPROPERTY()
  UAxiomGarageSubsystem *GarageSubsystem;
};
