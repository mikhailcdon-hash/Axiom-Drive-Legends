#pragma once

#include "CoreMinimal.h"
#include "AxiomIdentityTypes.generated.h"

UENUM(BlueprintType)
enum class EReputationType : uint8 {
  Respect, // Earned by performance and street cred
  Fear     // Earned by chaos and power
};

USTRUCT(BlueprintType)
struct FReputationStats {
  GENERATED_BODY()

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Identity")
  float Respect = 0.0f;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Identity")
  float Fear = 0.0f;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Identity")
  float GlobalStreetCred = 0.0f;
};

USTRUCT(BlueprintType)
struct FTattooData {
  GENERATED_BODY()

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Identity")
  FString TattooID;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Identity")
  FName BodyLocation; // e.g., 'LeftArm', 'Back'

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Identity")
  float Scale = 1.0f;
};
