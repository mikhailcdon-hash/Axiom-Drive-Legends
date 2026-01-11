#include "PCG/PCGNode_AroraVillas.h"
#include "Data/PCGPointData.h"
#include "Helpers/PCGAsync.h"
#include "PCGContext.h"
#include UE_INLINE_GENERATED_CPP_BY_NAME(PCGNode_AroraVillas)

FPCGElementPtr UPCGNode_AroraVillasSettings::CreateElement() const {
  return MakeShared<FPCGNode_AroraVillasElement>();
}

bool FPCGNode_AroraVillasElement::ExecuteInternal(FPCGContext *Context) const {
  const UPCGNode_AroraVillasSettings *Settings =
      Context->GetInputSettings<UPCGNode_AroraVillasSettings>();
  check(Settings);

  const TArray<FPCGTaggedData> &Inputs = Context->InputData.GetInputs();
  TArray<FPCGTaggedData> &Outputs = Context->OutputData.TaggedData;

  for (const FPCGTaggedData &Input : Inputs) {
    const UPCCGPointData *InputPointData = Cast<UPCCGPointData>(Input.Data);
    if (!InputPointData) {
      continue;
    }

    UPCGPointData *OutputData = NewObject<UPCGPointData>();
    OutputData->InitializeFromData(InputPointData);
    TArray<FPCGPoint> &OutPoints = OutputData->GetMutablePoints();

    const TArray<FPCGPoint> &InPoints = InputPointData->GetPoints();

    // Slope Threshold in Dot Product (Z up)
    // Angle 25 deg -> cos(25) ~= 0.906
    float NormalThreshold =
        FMath::Cos(FMath::DegreesToRadians(Settings->MaxSlopeAngle));

    for (const FPCGPoint &Point : InPoints) {
      FVector Location = Point.Transform.GetLocation();
      FVector UpVector = Point.Transform.GetUnitAxis(EAxis::Z);

      // Filter Logic
      if (Location.Z > Settings->MinHeight && UpVector.Z >= NormalThreshold) {
        // Valid Spot for Villa
        FPCGPoint &NewPoint = OutPoints.Add_GetRef(Point);

        // Align to road logic could go here, or be handled by SplineSampler
        // later
      }
    }

    Outputs.Add_GetRef(Input).Data = OutputData;
  }

  return true;
}
