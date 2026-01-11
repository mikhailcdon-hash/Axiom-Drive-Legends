#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PedestrianRoutineComponent.generated.h"

UENUM(BlueprintType)
enum class EPedestrianState : uint8 {
  Wandering,  // Casual walking
  Working,    // Walking to a workplace
  Shopping,   // Browsing stalls/shops
  Fleeing,    // Panicked running
  Watching,   // Standing and watching chaos
  Retaliating // Aggressive NPC fighting back
};

/**
 * Component for NPC pedestrians to follow daily routines and react to world
 * events.
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class AXIOMDRIVELEGENDS_API UPedestrianRoutineComponent
    : public UActorComponent {
  GENERATED_BODY()

public:
  UPedestrianRoutineComponent();

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|Routine")
  EPedestrianState CurrentState = EPedestrianState::Wandering;

  /** Updates the NPC's state based on surroundings */
  UFUNCTION(BlueprintCallable, Category = "AI|Routine")
  void UpdateState();

  /** Called when chaos is detected nearby */
  UFUNCTION(BlueprintCallable, Category = "AI|Routine")
  void ReactToChaos(FVector SourceLocation, float Intensity);

protected:
  virtual void BeginPlay() override;
  virtual void
  TickComponent(float DeltaTime, ELevelTick TickType,
                FActorComponentTickFunction *ThisTickFunction) override;

private:
  float ReputationInfluence = 0.0f;
  void HandleWandering();
  void HandleFleeing();
};
