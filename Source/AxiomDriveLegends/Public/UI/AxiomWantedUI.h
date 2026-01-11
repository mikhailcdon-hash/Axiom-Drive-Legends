#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "System/AxiomPoliceSubsystem.h"
#include "AxiomWantedUI.generated.h"

/**
 * UI Widget for displaying the current wanted level.
 */
UCLASS()
class AXIOMDRIVELEGENDS_API UAxiomWantedUI : public UUserWidget {
  GENERATED_BODY()

public:
  UFUNCTION(BlueprintPure, Category = "Wanted UI")
  FText GetWantedTierText() const;

  UFUNCTION(BlueprintPure, Category = "Wanted UI")
  FLinearColor GetTierColor() const;

  UFUNCTION(BlueprintPure, Category = "Wanted UI")
  FText GetEscalationReasonText() const;

  UFUNCTION(BlueprintPure, Category = "Wanted UI")
  bool IsWanted() const;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Wanted UI")
  float PulseSpeed = 2.0f;
};
