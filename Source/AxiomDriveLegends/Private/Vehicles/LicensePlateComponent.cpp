#include "Vehicles/LicensePlateComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/KismetMathLibrary.h"

ULicensePlateComponent::ULicensePlateComponent() {
  PrimaryComponentTick.bCanEverTick = false;
}

void ULicensePlateComponent::BeginPlay() {
  Super::BeginPlay();

  // Generate unique plate number on spawn
  if (PlateNumber.IsEmpty()) {
    GeneratePlateNumber();
  }

  RenderPlateText();
}

void ULicensePlateComponent::GeneratePlateNumber() {
  PlateNumber = GenerateRandomPlate();
  UE_LOG(LogTemp, Log, TEXT("License Plate: Generated %s"), *PlateNumber);
}

FString ULicensePlateComponent::GenerateRandomPlate() {
  // Generate format: AXD-1234
  // 3 letters + dash + 4 numbers

  FString Letters;
  for (int32 i = 0; i < 3; i++) {
    TCHAR RandomLetter = 'A' + FMath::RandRange(0, 25);
    Letters.AppendChar(RandomLetter);
  }

  int32 Numbers = FMath::RandRange(1000, 9999);

  return FString::Printf(TEXT("%s-%04d"), *Letters, Numbers);
}

void ULicensePlateComponent::DetachPlate() {
  if (!bIsAttached) {
    UE_LOG(LogTemp, Warning, TEXT("License Plate: Already detached"));
    return;
  }

  if (PlateMesh) {
    // Enable physics simulation
    PlateMesh->SetSimulatePhysics(true);
    PlateMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

    // Detach from parent
    PlateMesh->DetachFromComponent(
        FDetachmentTransformRules::KeepWorldTransform);

    bIsAttached = false;

    UE_LOG(LogTemp, Log, TEXT("License Plate: Detached %s (Physics enabled)"),
           *PlateNumber);
  }
}

void ULicensePlateComponent::AttachPlate(FString NewPlateNumber) {
  if (bIsAttached) {
    UE_LOG(LogTemp, Warning, TEXT("License Plate: Already attached"));
    return;
  }

  PlateNumber = NewPlateNumber;

  if (PlateMesh) {
    // Disable physics
    PlateMesh->SetSimulatePhysics(false);
    PlateMesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);

    // Reattach to parent
    PlateMesh->AttachToComponent(
        this, FAttachmentTransformRules::SnapToTargetIncludingScale);

    bIsAttached = true;

    RenderPlateText();

    UE_LOG(LogTemp, Log, TEXT("License Plate: Attached %s"), *PlateNumber);
  }
}

void ULicensePlateComponent::RenderPlateText() {
  // Mock implementation - in real game, this would:
  // 1. Create/update a dynamic material instance
  // 2. Render text to a render target
  // 3. Apply the render target to the plate mesh material

  UE_LOG(LogTemp, Verbose, TEXT("License Plate: Rendering text '%s'"),
         *PlateNumber);

  // In Blueprint/Editor, you would:
  // - Create a Material with a Texture Parameter
  // - Create a Dynamic Material Instance
  // - Use Canvas Render Target to draw the plate text
  // - Apply to PlateMesh
}
