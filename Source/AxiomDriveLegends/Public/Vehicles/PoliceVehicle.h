#pragma once

#include "CoreMinimal.h"
#include "Vehicles/AxiomVehicle.h"
#include "PoliceVehicle.generated.h"

UENUM(BlueprintType)
enum class EPoliceState : uint8 {
  Patrol,
  RespondToDisturbance,
  Pursuit,
  Protect
};

UCLASS()
class AXIOMDRIVELEGENDS_API APoliceVehicle : public AAxiomVehicle {
  GENERATED_BODY()

public:
  APoliceVehicle();

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Police AI")
  AActor *PursuitTarget;

  /** Hard cap for police speed. 180 km/h approx. */
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Police AI")
  float MaxChaseSpeedKmh = 180.0f;

  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Police AI")
  EPoliceState CurrentState = EPoliceState::Patrol;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Police AI")
  float AwarenessRadius = 5000.0f;

  UFUNCTION(BlueprintCallable, Category = "Police AI")
  void DisengagePursuit();

  /** Called by Audio System or GameState when a noise event occurs */
  UFUNCTION(BlueprintCallable, Category = "Police AI")
  void HearNoise(FVector Location, FString NoiseType);

  /** Updates awareness radius for night time operations */
  UFUNCTION(BlueprintCallable, Category = "Police AI")
  void OnNightShiftStarted();

  /** Spawns reinforcement units (Mock) */
  UFUNCTION(BlueprintCallable, Category = "Police AI")
  void CallReinforcements();

  UFUNCTION(BlueprintCallable, Category = "Police AI")
  void DispatchProtect(AActor *Vip);

protected:
  virtual void Tick(float DeltaSeconds) override;

  void CheckForArmedSuspects();
  void CheckForThreats();
  void CheckVipLegality();
  void CheckPlateStatus(AAxiomVehicle *Vehicle);

  UPROPERTY()
  AActor *ProtectedVip = nullptr;

private:
  // DisengagePursuit is public now, removed from private
};
