#pragma once

#include "CoreMinimal.h"
#include "PCGSettings.h"
#include "PCGNode_BustlongCity.generated.h"

UCLASS(BlueprintType, ClassGroup = (Procedural))
class AXIOMDRIVELEGENDS_API UPCGNode_BustlongCitySettings : public UPCGSettings
{
	GENERATED_BODY()

public:
	// PCGSettings interface
	virtual FPCGElementPtr CreateElement() const override;
	// End PCGSettings interface

	/** Size of each city block */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = Settings, meta = (ClampMin = "100.0"))
	float BlockSize = 2000.0f;

	/** Width of the alleyways between blocks */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = Settings, meta = (ClampMin = "10.0"))
	float AlleyWidth = 400.0f;

	/** Probability of a building spawning in a grid slot */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = Settings, meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float BuildingDensity = 0.9f;
};

class FPCGNode_BustlongCityElement : public IPCGElement
{
protected:
	virtual bool ExecuteInternal(FPCGContext* Context) const override;
};
