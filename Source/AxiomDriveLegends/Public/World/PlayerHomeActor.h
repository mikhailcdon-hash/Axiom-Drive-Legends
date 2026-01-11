#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PlayerHomeActor.generated.h"

/**
 * Represents the player's home/base in the world.
 */
UCLASS()
class AXIOMDRIVELEGENDS_API APlayerHomeActor : public AActor {
  GENERATED_BODY()

public:
  APlayerHomeActor();

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Home")
  FString HomeID = "StandardApartment";

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Home")
  float RentAmount = 500.0f;

  /** Opens the wardrobe/customizer */
  UFUNCTION(BlueprintCallable, Category = "Home")
  void OpenWardrobe();

  /** Triggers the sleep cycle */
  UFUNCTION(BlueprintCallable, Category = "Home")
  void Sleep(float Hours);

  /** Checks the physical mailbox for items/notices */
  UFUNCTION(BlueprintCallable, Category = "Home")
  void CheckMail();

  /** Interacting with the home actor */
  UFUNCTION(BlueprintCallable, Category = "Home")
  void Interact();

protected:
  virtual void BeginPlay() override;
};
