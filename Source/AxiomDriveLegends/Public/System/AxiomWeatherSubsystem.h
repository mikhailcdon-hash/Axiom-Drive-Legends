#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "AxiomWeatherSubsystem.generated.h"

UENUM(BlueprintType)
enum class EWeatherState : uint8 { Clear, Rain, Storm, Fog, Snow };

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnWeatherChanged, EWeatherState,
                                            NewWeather);

/**
 * Subsystem for managing global weather states and their environmental effects.
 */
UCLASS()
class AXIOMDRIVELEGENDS_API UAxiomWeatherSubsystem
    : public UGameInstanceSubsystem {
  GENERATED_BODY()

public:
  virtual void Initialize(FSubsystemCollectionBase &Collection) override;

  UFUNCTION(BlueprintCallable, Category = "Weather")
  void SetWeather(EWeatherState NewState);

  UFUNCTION(BlueprintPure, Category = "Weather")
  EWeatherState GetCurrentWeather() const { return CurrentWeather; }

  /** Returns factor for road friction (1.0 = Dry, 0.4 = Ice/Snow) */
  UFUNCTION(BlueprintPure, Category = "Weather")
  float GetRoadFrictionMultiplier() const;

  /** Returns detection range multiplier for police (1.0 = Clear, 0.3 = Thick
   * Fog) */
  UFUNCTION(BlueprintPure, Category = "Weather")
  float GetVisibilityMultiplier() const;

  UPROPERTY(BlueprintAssignable, Category = "Weather")
  FOnWeatherChanged OnWeatherChanged;

protected:
  void UpdateEnvironment();

private:
  EWeatherState CurrentWeather = EWeatherState::Clear;
};
