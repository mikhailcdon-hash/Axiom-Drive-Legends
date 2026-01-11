#include "Media/DashcamRecorder.h"
#include "GameFramework/Actor.h"

UDashcamRecorder::UDashcamRecorder() {
  PrimaryComponentTick.bCanEverTick = true;
}

void UDashcamRecorder::BeginPlay() { Super::BeginPlay(); }

void UDashcamRecorder::TickComponent(
    float DeltaTime, ELevelTick TickType,
    FActorComponentTickFunction *ThisTickFunction) {
  Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

  if (bIsRecording) {
    AnalyzeFrame();
  }
}

void UDashcamRecorder::ToggleRecording() {
  bIsRecording = !bIsRecording;

  if (bIsRecording) {
    // Start new clip
    CurrentClip = FRecordedClip();
    CurrentClip.Timestamp = FDateTime::Now();
    UE_LOG(LogTemp, Log, TEXT("Dashcam: REC START"));
  } else {
    // Save clip
    LastSavedClip = CurrentClip;
    UE_LOG(LogTemp, Log,
           TEXT("Dashcam: REC STOP. Saved Clip > MaxSpeed: %f, Tags: %d"),
           LastSavedClip.MaxSpeedKmh, LastSavedClip.EventTags.Num());
  }
}

void UDashcamRecorder::AnalyzeFrame() {
  AActor *Owner = GetOwner();
  if (!Owner)
    return;

  FVector Velocity = Owner->GetVelocity();
  float SpeedKmh = Velocity.Size() * 0.036f;

  // Track Max Speed
  if (SpeedKmh > CurrentClip.MaxSpeedKmh) {
    CurrentClip.MaxSpeedKmh = SpeedKmh;
  }

  // Detect Events
  if (SpeedKmh > 200.0f) {
    if (!CurrentClip.EventTags.Contains("HighSpeed")) {
      CurrentClip.EventTags.Add("HighSpeed");
      UE_LOG(LogTemp, Log, TEXT("Dashcam Event: HIGH SPEED DETECTED"));
    }
  }

  // Riot Detection
  if (bRiotActive) {
    if (!CurrentClip.EventTags.Contains("CivilUnrest")) {
      CurrentClip.EventTags.Add("CivilUnrest");
      UE_LOG(LogTemp, Log,
             TEXT("Dashcam Event: CIVIL UNREST CAPTURED (3x Bonus)"));
    }
  }

  // Placeholder for Drift Detection (checking lateral velocity vs forward)
  // if(FVector::DotProduct(Velocity.GetSafeNormal(),
  // Owner->GetActorForwardVector()) < 0.8f && SpeedKmh > 50)
  //     CurrentClip.EventTags.AddUnique("Drifting");
}

void UDashcamRecorder::SetRiotStatus(bool bActive) {
  bRiotActive = bActive;
  if (bRiotActive)
    UE_LOG(LogTemp, Warning,
           TEXT("[Dashcam] Riot Zone Entered. Bonuses Enabled."));
}
