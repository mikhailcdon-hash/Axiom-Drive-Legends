#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "VitalsComponent.generated.h"

UENUM(BlueprintType)
enum class EConsumableType : uint8 { Water, EnergyDrink, Snack, Meal };

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class AXIOMDRIVELEGENDS_API UVitalsComponent : public UActorComponent {
  GENERATED_BODY()

public:
  UVitalsComponent();

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival")
  float Hunger = 100.0f;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival")
  float Thirst = 100.0f;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival")
  float Health = 100.0f;

  /** If true, the player is suffering from fatigue/debuffs */
  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Survival")
  bool bIsFatigued = false;

  UFUNCTION(BlueprintCallable, Category = "Survival")
  void Consume(float Amount, EConsumableType Type);

  virtual void
  TickComponent(float DeltaTime, ELevelTick TickType,
                FActorComponentTickFunction *ThisTickFunction) override;

protected:
  virtual void BeginPlay() override;

  void CheckFatigue();
  void ApplyVehicleDebuff(float Severity);
};
