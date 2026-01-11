#pragma once

#include "CoreMinimal.h"
#include "PCGSettings.h"
#include "PCGNode_AroraVillas.generated.h"

UCLASS(BlueprintType, ClassGroup = (Procedural))
class AXIOMDRIVELEGENDS_API UPCGNode_AroraVillasSettings : public UPCGSettings {
  GENERATED_BODY()

public:
  virtual FPCGElementPtr CreateElement() const override;

  /** Minimum height to start spawning villas (Cliff height) */
  UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = Settings)
  float MinHeight = 1500.0f;

  /** Slope threshold for "Flat" areas on cliffs */
  UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = Settings)
  float MaxSlopeAngle = 25.0f;
};

class FPCGNode_AroraVillasElement : public IPCGElement {
protected:
  virtual bool ExecuteInternal(FPCGContext *Context) const override;
};
