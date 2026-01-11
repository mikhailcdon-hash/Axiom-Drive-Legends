#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "NavigationPath.h"
#include "AxiomNavigationManager.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class AXIOMDRIVELEGENDS_API UAxiomNavigationManager : public UActorComponent {
  GENERATED_BODY()

public:
  UAxiomNavigationManager();

  UPROPERTY(BlueprintReadOnly, Category = "Navigation")
  FVector GPSTarget;

  UPROPERTY(BlueprintReadOnly, Category = "Navigation")
  TArray<FVector> PathPoints;

  UPROPERTY(BlueprintReadOnly, Category = "Navigation")
  bool bHasActiveRoute = false;

  UPROPERTY(EditDefaultsOnly, Category = "Navigation")
  float OffPathThreshold = 1000.0f; // 10 meters in cm

  UPROPERTY(EditDefaultsOnly, Category = "Navigation")
  float RerouteCheckInterval = 1.0f; // Check every second

  UFUNCTION(BlueprintCallable, Category = "Navigation")
  void SetGPSTarget(FVector TargetLocation);

  UFUNCTION(BlueprintCallable, Category = "Navigation")
  void ClearRoute();

  UFUNCTION(BlueprintCallable, Category = "Navigation")
  float GetDistanceToDestination() const;

protected:
  virtual void BeginPlay() override;
  virtual void
  TickComponent(float DeltaTime, ELevelTick TickType,
                FActorComponentTickFunction *ThisTickFunction) override;

private:
  void ComputeRoute();
  void CheckOffPath();
  FVector GetClosestPointOnPath(const FVector &PlayerLocation) const;

  float TimeSinceLastCheck = 0.0f;
};
