#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "TrafficRulesManager.generated.h"

UENUM(BlueprintType)
enum class ETrafficSide : uint8 { Left, Right };

UCLASS()
class AXIOMDRIVELEGENDS_API UTrafficRulesManager
    : public UGameInstanceSubsystem {
  GENERATED_BODY()

public:
  virtual void Initialize(FSubsystemCollectionBase &Collection) override;

  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Traffic Rules")
  bool bIsLeftHandTraffic = true; // Default to LHT (Australian/UK style)

  UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Traffic Rules")
  ETrafficSide PreferredLaneSide = ETrafficSide::Left;

  UFUNCTION(BlueprintCallable, Category = "Traffic Rules")
  ETrafficSide GetPreferredLane() const;

  UFUNCTION(BlueprintCallable, Category = "Traffic Rules")
  FString GetGiveWayDirection() const;

  UFUNCTION(BlueprintCallable, Category = "Traffic Rules")
  bool IsLeftHandTraffic() const { return bIsLeftHandTraffic; }

  UFUNCTION(BlueprintCallable, Category = "Traffic Rules")
  ETrafficSide GetDriverSide() const;
};
