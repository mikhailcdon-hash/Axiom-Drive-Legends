#pragma once

#include "CoreMinimal.h"
#include "Data/VehicleRarityData.h"
#include "PCGSettings.h"
#include "PCGNode_CollectibleSpawner.generated.h"

UCLASS(BlueprintType, ClassGroup = (Procedural))
class AXIOMDRIVELEGENDS_API UPCGNode_CollectibleSpawnerSettings
    : public UPCGSettings {
  GENERATED_BODY()

public:
  virtual FPCGElementPtr CreateElement() const override;

  /** Vehicle Type to filter for (e.g. Legend for wrecks) */
  UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = Settings)
  EVehicleType TargetType = EVehicleType::Legend;
};

class FPCGNode_CollectibleSpawnerElement : public IPCGElement {
protected:
  virtual bool ExecuteInternal(FPCGContext *Context) const override;
};
