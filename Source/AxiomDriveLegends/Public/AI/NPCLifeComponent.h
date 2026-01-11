#pragma once

#include "Components/ActorComponent.h"
#include "CoreMinimal.h"
#include "NPCLifeComponent.generated.h"

UENUM(BlueprintType)
enum class ENPCRoutineState : uint8 {
  Commuting,
  Working,
  Errands,
  Socializing,
  Resting,
  CriminalActivity
};

/**
 * Component managing NPC daily routines, needs, and personality-driven choices.
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class AXIOMDRIVELEGENDS_API UNPCLifeComponent : public UActorComponent {
  GENERATED_BODY()

public:
  UNPCLifeComponent();

  virtual void
  TickComponent(float DeltaTime, ELevelTick TickType,
                FActorComponentTickFunction *ThisTickFunction) override;

  /** Updates NPC behavior based on global game time */
  UFUNCTION(BlueprintCallable, Category = "AI|LifeSimulation")
  void UpdateRoutine(float InGameHour);

protected:
  /** Needs scales (0-1) */
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Needs")
  float Energy = 1.0f;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Needs")
  float Money = 0.5f;

  /** Traits (0-1) */
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Traits")

  float Lawfulness = 0.8f;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Traits")
  float RiskTolerance = 0.5f;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Traits")
  float Greed = 0.3f;

  /** Memory of recent interactions (Target Actor Name -> Action Type) */
  UPROPERTY(VisibleAnywhere, Category = "AI|Memory")
  TMap<FString, FString> InteractionMemory;

  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI|Simulation")
  ENPCRoutineState CurrentState = ENPCRoutineState::Resting;

private:
  void DecideNextActivity();
  void HandleSocialInteraction(AActor *OtherActor);
};
