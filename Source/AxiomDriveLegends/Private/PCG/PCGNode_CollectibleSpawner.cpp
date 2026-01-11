#include "PCG/PCGNode_CollectibleSpawner.h"
#include "Data/PCGPointData.h"
#include "Helpers/PCGAsync.h"
#include "PCGContext.h"
#include UE_INLINE_GENERATED_CPP_BY_NAME(PCGNode_CollectibleSpawner)

FPCGElementPtr UPCGNode_CollectibleSpawnerSettings::CreateElement() const {
  return MakeShared<FPCGNode_CollectibleSpawnerElement>();
}

bool FPCGNode_CollectibleSpawnerElement::ExecuteInternal(
    FPCGContext *Context) const {
  const UPCGNode_CollectibleSpawnerSettings *Settings =
      Context->GetInputSettings<UPCGNode_CollectibleSpawnerSettings>();
  check(Settings);

  const TArray<FPCGTaggedData> &Inputs = Context->InputData.GetInputs();
  TArray<FPCGTaggedData> &Outputs = Context->OutputData.TaggedData;

  for (const FPCGTaggedData &Input : Inputs) {
    const UPCGSpatialData *SpatialInput = Cast<UPCGSpatialData>(Input.Data);
    if (!SpatialInput)
      continue;

    UPCGPointData *OutputData = NewObject<UPCGPointData>();
    OutputData->InitializeFromData(SpatialInput);
    TArray<FPCGPoint> &OutPoints = OutputData->GetMutablePoints();

    // In a real scenario:
    // 1. Query AssetRegistry for UVehicleRarityData assets.
    // 2. Filter by Settings->TargetType (e.g. Legend).
    // 3. For each found asset, spawn a point.

    // Placeholder Logic: Spawn 5 random "Collectible" points
    for (int i = 0; i < 5; ++i) {
      FPCGPoint &Point = OutPoints.Emplace_GetRef();
      Point.Transform.SetLocation(FVector(FMath::RandRange(-5000, 5000),
                                          FMath::RandRange(-5000, 5000), 0));
      // Metadata: "VehicleAsset" = "DA_Veneno"
    }

    Outputs.Add_GetRef(Input).Data = OutputData;
  }

  return true;
}
