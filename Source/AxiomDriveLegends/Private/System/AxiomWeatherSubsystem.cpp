#include "System/AxiomWeatherSubsystem.h"
#include "System/AxiomPoliceSubsystem.h"

void UAxiomWeatherSubsystem::Initialize(FSubsystemCollectionBase &Collection) {
  Super::Initialize(Collection);
}

void UAxiomWeatherSubsystem::SetWeather(EWeatherState NewState) {
  if (CurrentWeather == NewState)
    return;

  CurrentWeather = NewState;
  OnWeatherChanged.Broadcast(CurrentWeather);
  UpdateEnvironment();

  UE_LOG(LogTemp, Warning, TEXT("Weather: Changed to state %d"),
         (uint8)CurrentWeather);
}

float UAxiomWeatherSubsystem::GetRoadFrictionMultiplier() const {
  switch (CurrentWeather) {
  case EWeatherState::Rain:
    return 0.7f;
  case EWeatherState::Storm:
    return 0.5f;
  case EWeatherState::Snow:
    return 0.3f;
  default:
    return 1.0f;
  }
}

float UAxiomWeatherSubsystem::GetVisibilityMultiplier() const {
  switch (CurrentWeather) {
  case EWeatherState::Fog:
    return 0.2f;
  case EWeatherState::Storm:
    return 0.5f;
  case EWeatherState::Rain:
    return 0.8f;
  default:
    return 1.0f;
  }
}

void UAxiomWeatherSubsystem::UpdateEnvironment() {
  // Logic: Update SkySphere, PostProcess, and Global Material Parameters
}
