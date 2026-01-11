#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MilitaryZoneTrigger.generated.h"

/**
 * Trigger volume for detecting trespassing in military zones.
 */
UCLASS()
class AXIOMDRIVELEGENDS_API AMilitaryZoneTrigger : public AActor {
  GENERATED_BODY()

public:
  AMilitaryZoneTrigger();

protected:
  virtual void BeginPlay() override;

  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Military")
  class UBoxComponent *CollisionComponent;

  UFUNCTION()
  void OnOverlapBegin(UPrimitiveComponent *OverlappedComp, AActor *OtherActor,
                      UPrimitiveComponent *OtherComp, int32 OtherBodyIndex,
                      bool bFromSweep, const FHitResult &SweepResult);

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Military")
  bool bIsTheftZone = false;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Military")
  FName AssetID = "Stinger_Missile_Pod";
};
