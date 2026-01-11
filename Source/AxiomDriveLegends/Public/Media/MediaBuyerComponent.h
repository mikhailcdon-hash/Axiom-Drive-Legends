#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Media/DashcamRecorder.h"
#include "MediaBuyerComponent.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class AXIOMDRIVELEGENDS_API UMediaBuyerComponent : public UActorComponent {
  GENERATED_BODY()

public:
  UMediaBuyerComponent();

  /** Returns the AXD value of the clip */
  UFUNCTION(BlueprintCallable, Category = "Black Market")
  float EvaluateClip(FRecordedClip Clip);

protected:
  virtual void BeginPlay() override;
};
