#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "AxiomCultureSubsystem.generated.h"

/**
 * Manages radio stations, graffiti patterns, and regional dialogue variations.
 */
UCLASS()
class AXIOMDRIVELEGENDS_API UAxiomCultureSubsystem : public UWorldSubsystem {
  GENERATED_BODY()

public:
  /** Returns a localized slang string for a district */
  FString GetDistrictSlang(FName DistrictID) const;

  /** Updates the active radio station frequency/content */
  void UpdateRadioBroadcast(FString StationName, FString CurrentTrack);

  /** Records new graffiti placement by gangs/protesters */
  void RegisterGraffiti(FVector Location, FString Style);
};
