#include "PCG/PCGNode_BustlongCity.h"
#include "Data/PCGPointData.h"
#include "Helpers/PCGAsync.h"
#include "PCGContext.h"
#include UE_INLINE_GENERATED_CPP_BY_NAME(PCGNode_BustlongCity)

FPCGElementPtr UPCGNode_BustlongCitySettings::CreateElement() const {
  return MakeShared<FPCGNode_BustlongCityElement>();
}

bool FPCGNode_BustlongCityElement::ExecuteInternal(FPCGContext *Context) const {
  const UPCGNode_BustlongCitySettings *Settings =
      Context->GetInputSettings<UPCGNode_BustlongCitySettings>();
  check(Settings);

  // Boilerplate input data retrieval
  const TArray<FPCGTaggedData> &Inputs = Context->InputData.GetInputs();
  TArray<FPCGTaggedData> &Outputs = Context->OutputData.TaggedData;

  // Simple logic: We generally expect a Spatial Input (like a Volume or
  // Landscape data) to bound our city generation. For this example, we generate
  // points within the bounds of the input.

  for (const FPCGTaggedData &Input : Inputs) {
    const UPCGSpatialData *SpatialNodes = Cast<UPCGSpatialData>(Input.Data);
    if (!SpatialNodes) {
      continue;
    }

    // Create Output Data
    UPCGPointData *OutputData = NewObject<UPCGPointData>();
    OutputData->InitializeFromData(SpatialNodes);
    TArray<FPCGPoint> &OutPoints = OutputData->GetMutablePoints();

    // Get Bounds
    FBox Bounds = SpatialNodes->GetBounds();
    FVector Min = Bounds.Min;
    FVector Max = Bounds.Max;

    float Step = Settings->BlockSize + Settings->AlleyWidth;

    // Metadata
    UPCGMetadata *Metadata = OutputData->Metadata;
    FPCGMetadataAttribute<bool> *AlleyAttribute =
        Metadata->CreateAttribute<bool>(FName("IsAlley"), false, false, true);
    FPCGMetadataAttribute<bool> *MegaLightAttribute =
        Metadata->CreateAttribute<bool>(FName("HasMegaLight"), false, false,
                                        true);

    int32 GridX = 0;
    for (float X = Min.X; X < Max.X; X += Step) {
      int32 GridY = 0;
      for (float Y = Min.Y; Y < Max.Y; Y += Step) {
        FVector Pos(X, Y,
                    Min.Z); // Fixed Z for now, ideally raycast to landscape

        // Building Point
        if (FMath::Frand() < Settings->BuildingDensity) {
          FPCGPoint &Point = OutPoints.Emplace_GetRef();
          Point.Transform.SetLocation(Pos);
          Point.SetExtents(FVector(Settings->BlockSize / 2));

          // MegaLight logic: Every 3rd building roughly
          bool bHasLight = ((GridX + GridY) % 3 == 0);

          PCGMetadataEntryKey EntryKey = Point.MetadataEntry;
          AlleyAttribute->SetValue(EntryKey, false);
          MegaLightAttribute->SetValue(EntryKey, bHasLight);
        }

        // Connector / Alley Logic (Approximation)
        // We could spawn specific connector points between grids

        GridY++;
      }
      GridX++;
    }

    Outputs.Add_GetRef(Input).Data = OutputData;
  }

  return true;
}
