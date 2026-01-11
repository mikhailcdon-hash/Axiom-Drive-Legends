#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "DashcamRecorder.generated.h"

USTRUCT(BlueprintType)
struct FRecordedClip {
  GENERATED_BODY()

  UPROPERTY(BlueprintReadOnly)
  float MaxSpeedKmh = 0.0f;

  UPROPERTY(BlueprintReadOnly)
  TArray<FString> EventTags; // "Drifting", "NearMiss", etc.

  UPROPERTY(BlueprintReadOnly)
  FDateTime Timestamp;
};

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class AXIOMDRIVELEGENDS_API UDashcamRecorder : public USceneComponent {
  GENERATED_BODY()

public:
  UDashcamRecorder();

  UPROPERTY(BlueprintReadOnly, Category = "Media")
  bool bIsRecording = false;

  UPROPERTY(BlueprintReadOnly, Category = "Media")
  FRecordedClip CurrentClip;

  UPROPERTY(BlueprintReadOnly, Category = "Media")
  FRecordedClip LastSavedClip;

  UFUNCTION(BlueprintCallable, Category = "Media")
  void ToggleRecording();

  UFUNCTION(BlueprintCallable, Category = "Media")
  void SetRiotStatus(bool bActive);

  UPROPERTY(BlueprintReadOnly, Category = "Media")
  bool bRiotActive = false;

  virtual void
  TickComponent(float DeltaTime, ELevelTick TickType,
                FActorComponentTickFunction *ThisTickFunction) override;

protected:
  virtual void BeginPlay() override;

  void AnalyzeFrame();
};
