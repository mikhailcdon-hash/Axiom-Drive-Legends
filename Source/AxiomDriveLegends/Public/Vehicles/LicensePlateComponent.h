#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "LicensePlateComponent.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class AXIOMDRIVELEGENDS_API ULicensePlateComponent : public USceneComponent {
  GENERATED_BODY()

public:
  ULicensePlateComponent();

  UPROPERTY(BlueprintReadOnly, Category = "License Plate")
  FString PlateNumber;

  UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "License Plate")
  UStaticMeshComponent *PlateMesh;

  UPROPERTY(BlueprintReadOnly, Category = "License Plate")
  bool bIsAttached = true;

  UPROPERTY(EditDefaultsOnly, Category = "License Plate")
  bool bIsLegendaryVehicle = false;

  UFUNCTION(BlueprintCallable, Category = "License Plate")
  void GeneratePlateNumber();

  UFUNCTION(BlueprintCallable, Category = "License Plate")
  void DetachPlate();

  UFUNCTION(BlueprintCallable, Category = "License Plate")
  void AttachPlate(FString NewPlateNumber);

  UFUNCTION(BlueprintCallable, Category = "License Plate")
  FString GetPlateNumber() const { return PlateNumber; }

  UFUNCTION(BlueprintCallable, Category = "License Plate")
  bool HasPlate() const { return bIsAttached; }

protected:
  virtual void BeginPlay() override;

private:
  void RenderPlateText();
  FString GenerateRandomPlate();
};
