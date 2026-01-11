#include "PCG/PCGNode_WastelandScatter.h"
#include "Data/PCGPointData.h"
#include "Helpers/PCGAsync.h"
#include "PCGContext.h"
#include UE_INLINE_GENERATED_CPP_BY_NAME(PCGNode_WastelandScatter)

FPCGElementPtr UPCGNode_WastelandScatterSettings::CreateElement() const {
  return MakeShared<FPCGNode_WastelandScatterElement>();
}

bool FPCGNode_WastelandScatterElement::ExecuteInternal(
    FPCGContext *Context) const {
  const UPCGNode_WastelandScatterSettings *Settings =
      Context->GetInputSettings<UPCGNode_WastelandScatterSettings>();
  check(Settings);

  const TArray<FPCGTaggedData> &Inputs = Context->InputData.GetInputs();
  TArray<FPCGTaggedData> &Outputs = Context->OutputData.TaggedData;

  for (const FPCGTaggedData &Input : Inputs) {
    const UPCGSpatialData *SpatialInput = Cast<UPCGSpatialData>(Input.Data);
    if (!SpatialInput) {
      continue;
    }

    UPCGPointData *OutputData = NewObject<UPCGPointData>();
    const UPCGPointData *InputPointData =
        Cast<const UPCGPointData>(SpatialInput);

    if (InputPointData) {
      OutputData->InitializeFromData(InputPointData);
    }

    TArray<FPCGPoint> &OutPoints = OutputData->GetMutablePoints();
    if (InputPointData) {
      OutPoints = InputPointData->GetPoints();
    }

    FRotator WindRot = Settings->WindDirection.Rotation();

    for (FPCGPoint &Point : OutPoints) {
      // Apply Wind Alignment
      FRotator BaseRot = WindRot;

      // Add Randomness
      float RandYaw = (FMath::Frand() * 2.0f - 1.0f) * 180.0f *
                      Settings->AlignmentRandomness;
      BaseRot.Yaw += RandYaw;

      Point.Transform.SetRotation(BaseRot.Quaternion());
    }

    Outputs.Add_GetRef(Input).Data = OutputData;
  }

  return true;
}
