#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DestructibleComponent.generated.h"

UENUM(BlueprintType)
enum class EDestructionTier : uint8 {
  Low,    // Signs, fences, lamps (Cheap)
  Medium, // Storefronts, small garages, basic cars (Moderate)
  High,   // Landmarks, landmarks, government buildings (Critical/Landmark)
  Infrastructure // Bridges, power lines, critical grid (Extreme)
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDestructionStateChanged, float,
                                            HealthPercentage);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnObjectDestroyed, AActor *,
                                             Causer, EDestructionTier, Tier);

/**
 * Component that adds destructibility logic to any actor.
 * Tracks health and reports destruction events to the law enforcement system.
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class AXIOMDRIVELEGENDS_API UDestructibleComponent : public UActorComponent {
  GENERATED_BODY()

public:
  UDestructibleComponent();

  /** Current structural integrity */
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Destruction")
  float Health = 100.0f;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Destruction")
  float MaxHealth = 100.0f;

  /** Value tier of this object */
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Destruction")
  EDestructionTier Tier = EDestructionTier::Low;

  /** Unique ID for world memory persistence */
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Destruction")
  FString PersistenceID;

  /** Applies damage to the structure */
  UFUNCTION(BlueprintCallable, Category = "Destruction")
  void TakeDestructionDamage(float Amount, AActor *Causer);

  UPROPERTY(BlueprintAssignable, Category = "Destruction")
  FOnDestructionStateChanged OnHealthChanged;

  UPROPERTY(BlueprintAssignable, Category = "Destruction")
  FOnObjectDestroyed OnDestroyed;

protected:
  virtual void BeginPlay() override;
  virtual void
  TickComponent(float DeltaTime, ELevelTick TickType,
                FActorComponentTickFunction *ThisTickFunction) override;

private:
  bool bIsDestroyed = false;
  void HandleDestruction(AActor *Causer);
};
