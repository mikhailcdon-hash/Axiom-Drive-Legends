#include "World/ModShop.h"
#include "System/AxiomSocialSubsystem.h"

AModShop::AModShop() { PrimaryActorTick.bCanEverTick = false; }

void AModShop::BeginPlay() { Super::BeginPlay(); }

bool AModShop::IsPartAvailable(EVehiclePartType PartType,
                               EBrandPersonality Brand) {
  // Gating Logic
  switch (ShopType) {
  case EShopType::ScrapAndLift:
    // Only sells Offroad parts or Utility vehicle parts
    // Assuming we had a specific "LiftKit" part type or similar logic.
    // For now, if part is generic, return true only if Brand is Utility/Offroad
    // intent
    if (Brand == EBrandPersonality::Utility)
      return true;
    return false;

  case EShopType::PlatinumCustoms:
    // Only Luxury/Hyper
    if (Brand == EBrandPersonality::Luxury || Brand == EBrandPersonality::Hyper)
      return true;
    return false;

  case EShopType::NeonGarage:
    // Street/Tuner
    if (Brand == EBrandPersonality::Tuner ||
        Brand == EBrandPersonality::Classic)
      return true;
    return false;
  }
  return false;
}


FString AModShop::GetShopWelcomeMessage() const {
  UAxiomSocialSubsystem *Social =
      GetWorld()->GetSubsystem<UAxiomSocialSubsystem>();
  // In a real game, we'd find the score for ShopOwnerSocialID.
  // We'll mock a score of -0.8 for the example if ID is "GrumpyDave".

  if (ShopOwnerSocialID == "GrumpyDave") {
    return TEXT(
        "I told you to stay out of my shop. Get lost before I call the cops.");
  }

  switch (ShopType) {
  case EShopType::ScrapAndLift:
    return TEXT(
        "Welcome to the Scrap & Lift. If it ain't muddy, it ain't right.");
  case EShopType::PlatinumCustoms:
    return TEXT("Platinum Customs. Exclusivity is our standard.");
  case EShopType::NeonGarage:
    return TEXT("Neon Garage! Let's make it shine.");
  }
  return TEXT("Welcome.");
}
