#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "AxiomMinimapWidget.generated.h"

UCLASS()
class AXIOMDRIVELEGENDS_API UAxiomMinimapWidget : public UUserWidget {
  GENERATED_BODY()

public:
  UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Minimap")
  float MinimapZoom = 1.0f;

  UPROPERTY(EditDefaultsOnly, Category = "Minimap")
  float MinZoom = 0.5f;

  UPROPERTY(EditDefaultsOnly, Category = "Minimap")
  float MaxZoom = 2.0f;

  UPROPERTY(EditDefaultsOnly, Category = "Minimap")
  float ZoomSpeedThreshold = 3000.0f; // cm/s (30 m/s)

  UFUNCTION(BlueprintCallable, Category = "Minimap")
  void UpdateZoom(float VehicleSpeed);

  UFUNCTION(BlueprintCallable, Category = "Minimap")
  TArray<FVector> GetPathPoints() const;

  UFUNCTION(BlueprintCallable, Category = "Minimap")
  bool HasActivePath() const;

protected:
  virtual void NativeTick(const FGeometry &MyGeometry,
                          float InDeltaTime) override;

private:
  void UpdatePathVisualization();
};
