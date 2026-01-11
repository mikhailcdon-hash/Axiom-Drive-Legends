#include "System/AxiomCultureSubsystem.h"

FString UAxiomCultureSubsystem::GetDistrictSlang(FName DistrictID) const {
  if (DistrictID == "Bustlong")
    return "Bruv";
  if (DistrictID == "Arora")
    return "Dah-ling";
  if (DistrictID == "Wasteland")
    return "Scrapper";
  return "Mate";
}

void UAxiomCultureSubsystem::UpdateRadioBroadcast(FString StationName,
                                                  FString CurrentTrack) {
  UE_LOG(LogTemp, Log, TEXT("Radio [%s]: Now playing %s"), *StationName,
         *CurrentTrack);
}

void UAxiomCultureSubsystem::RegisterGraffiti(FVector Location, FString Style) {
  UE_LOG(LogTemp, Log, TEXT("Culture: New %s style graffiti appeared at %s"),
         *Style, *Location.ToString());
}
