#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AxiomPhoneComponent.generated.h"

/**
 * Service types available via the Phone app.
 */
UENUM(BlueprintType)
enum class EPhoneService : uint8 {
  FuelDelivery,
  FoodDelivery,
  EmergencyRoadside,
  MedicalAssistance,
  AIAnalysis
};

/**
 * Component for managing the in-game smartphone contacts and services.
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class AXIOMDRIVELEGENDS_API UAxiomPhoneComponent : public UActorComponent {
  GENERATED_BODY()

public:
  UAxiomPhoneComponent();

  /** Initiates a call to a specific service */
  UFUNCTION(BlueprintCallable, Category = "Phone")
  void CallService(EPhoneService Service);

  /** Adds a contact to the saved list */
  UFUNCTION(BlueprintCallable, Category = "Phone")
  void SaveContact(FString Name, FString ID);

protected:
  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Phone")
  TMap<FString, FString> SavedContacts;

  /** AXD fee for different services */
  UPROPERTY(EditDefaultsOnly, Category = "Phone")
  float FuelFee = 150.0f;

  UPROPERTY(EditDefaultsOnly, Category = "Phone")
  float FoodFee = 45.0f;

private:
  void ProcessServiceRequest(EPhoneService Service);
};
