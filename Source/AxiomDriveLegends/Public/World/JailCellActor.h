#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "World/WorldInteractable.h"
#include "JailCellActor.generated.h"

/**
 * Actor representing the jail cell environment.
 * Contains a bed that allows the player to "Pass Time" and finish their
 * sentence.
 */
UCLASS()
class AXIOMDRIVELEGENDS_API AJailCellActor : public AActor {
  GENERATED_BODY()

public:
  AJailCellActor();

  /** Interaction with the bed */
  UFUNCTION(BlueprintCallable, Category = "Jail")
  void InteractWithBed();

  /** Skips time and updates the sentence */
  UFUNCTION(BlueprintCallable, Category = "Jail")
  void PassTime(float HoursToSkip);

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Jail")
  FVector ReleaseLocation =
      FVector(1000.0f, 1000.0f, 100.0f); // Bustlong Police Station

protected:
  virtual void BeginPlay() override;

private:
  void CheckSentenceCompletion();
};
