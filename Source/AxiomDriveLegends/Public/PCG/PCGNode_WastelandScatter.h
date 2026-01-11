#pragma once

#include "CoreMinimal.h"
#include "PCGSettings.h"
#include "PCGNode_WastelandScatter.generated.h"

UCLASS(BlueprintType, ClassGroup = (Procedural))
class AXIOMDRIVELEGENDS_API UPCGNode_WastelandScatterSettings
    : public UPCGSettings {
  GENERATED_BODY()

public:
  virtual FPCGElementPtr CreateElement() const override;

  /** Global Wind Direction for alignment */
  UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = Settings)
  FVector WindDirection = FVector(1.0f, 0.0f, 0.0f);

  /** Randomness of alignment (0 = Strict Wind, 1 = Complete Random) */
  UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = Settings,
            meta = (ClampMin = "0.0", ClampMax = "1.0"))
  float AlignmentRandomness = 0.2f;
};

class FPCGNode_WastelandScatterElement : public IPCGElement {
protected:
  virtual bool ExecuteInternal(FPCGContext *Context) const override;
};
