#include "Media/MediaBuyerComponent.h"

UMediaBuyerComponent::UMediaBuyerComponent() {
  PrimaryComponentTick.bCanEverTick = false;
}

void UMediaBuyerComponent::BeginPlay() { Super::BeginPlay(); }

float UMediaBuyerComponent::EvaluateClip(FRecordedClip Clip) {
  float BaseValue = 0.0f;

  // Value based on Speed
  if (Clip.MaxSpeedKmh > 100.0f) {
    BaseValue += (Clip.MaxSpeedKmh * 2.0f); // $200 for 100kmh, $600 for 300kmh
  }

  // Value based on Events
  for (const FString &Tag : Clip.EventTags) {
    if (Tag == "HighSpeed")
      BaseValue += 500.0f;
    if (Tag == "Drifting")
      BaseValue += 300.0f;
    if (Tag == "NearMiss")
      BaseValue += 150.0f;
    if (Tag == "PoliceChase")
      BaseValue += 1000.0f; // High Risk
  }

  UE_LOG(
      LogTemp, Log,
      TEXT(
          "Media Buyer: Evaluated Clip. MaxSpeed: %f, Tags: %d. Value: %f AXD"),
      Clip.MaxSpeedKmh, Clip.EventTags.Num(), BaseValue);

  return BaseValue;
}
