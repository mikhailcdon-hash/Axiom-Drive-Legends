#include "System/AxiomAIDataSerializer.h"
#include "Dom/JsonObject.h"
#include "Serialization/JsonSerializer.h"

FString UAxiomAIDataSerializer::SerializeVehicleData(AActor *Vehicle) {
  if (!Vehicle)
    return TEXT("{}");

  TSharedPtr<FJsonObject> RootObject = MakeShareable(new FJsonObject());

  RootObject->SetStringField(TEXT("id"), Vehicle->GetName());
  RootObject->SetNumberField(TEXT("mileage"), 12500.5f);      // Mocked
  RootObject->SetNumberField(TEXT("damage_severity"), 0.15f); // Mocked

  TArray<TSharedPtr<FJsonValue>> Mods;
  Mods.Add(MakeShareable(new FJsonValueString(TEXT("Turbo Stage 2"))));
  Mods.Add(MakeShareable(new FJsonValueString(TEXT("Illegal NOS-Link"))));
  RootObject->SetArrayField(TEXT("installed_mods"), Mods);

  FString OutputString;
  TSharedRef<TJsonWriter<>> Writer =
      TJsonWriterFactory<>::Create(&OutputString);
  FJsonSerializer::Serialize(RootObject.ToSharedRef(), Writer);

  return OutputString;
}

FString UAxiomAIDataSerializer::SerializeEconomyState(float GlobalReputation,
                                                      float HeatLevel) {
  TSharedPtr<FJsonObject> RootObject = MakeShareable(new FJsonObject());

  RootObject->SetNumberField(TEXT("player_rep"), GlobalReputation);
  RootObject->SetNumberField(TEXT("current_heat"), HeatLevel);
  RootObject->SetStringField(TEXT("market_status"), TEXT("volatile"));

  FString OutputString;
  TSharedRef<TJsonWriter<>> Writer =
      TJsonWriterFactory<>::Create(&OutputString);
  FJsonSerializer::Serialize(RootObject.ToSharedRef(), Writer);

  return OutputString;
}
