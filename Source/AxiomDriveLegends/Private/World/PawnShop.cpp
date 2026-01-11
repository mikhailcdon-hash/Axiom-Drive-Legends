#include "World/PawnShop.h"

APawnShop::APawnShop() {}

void APawnShop::BeginPlay() {
  Super::BeginPlay();
  UE_LOG(LogTemp, Log, TEXT("PawnShop: Open for business. We verify nothing."));
}

void APawnShop::Interact() {
  UE_LOG(LogTemp, Log, TEXT("PawnShop: 'Got something hot? I'm buying.'"));
}

void APawnShop::EvaluateItemWithAI(EStolenItemType Item, float BaseValue) {
  UAxiomAISubsystem *AISys =
      GetGameInstance()->GetSubsystem<UAxiomAISubsystem>();
  if (AISys) {
    FString Data = TEXT("{\"item_type\": \"stolen_good\", \"base_val\": ") +
                   FString::SanitizeFloat(BaseValue) + TEXT("}");
    // AISys->RequestAnalysis(Data, ...);
    UE_LOG(LogTemp, Log, TEXT("PawnShop: AI Analysis requested for item."));
  }
}

void APawnShop::SellItem(EStolenItemType Item, float BaseValue,
                         UAxiomGameInstance *GI) {
  if (!GI)
    return;

  float Multiplier = 1.0f;

  // High Civil Unrest = More Demand for Chaos/Weapons/Intel
  float Unrest = GI->GlobalCivilUnrest;

  if (Unrest > 0.5f) {
    Multiplier += 0.5f; // +50% payout
  }

  if (Item == EStolenItemType::Weapon && Unrest > 0.8f) {
    Multiplier += 1.0f; // Weapons payout double in full riot
  }

  float FinalPayout = BaseValue * Multiplier;
  GI->AddFunds(FinalPayout);

  UE_LOG(LogTemp, Log,
         TEXT("PawnShop: Bought item for %f (Multiplier: %f). Local Tension "
              "works for us."),
         FinalPayout, Multiplier);
}

void APawnShop::SellLicensePlate(FString PlateNumber, bool bIsLegendary,
                                 UAxiomGameInstance *GI) {
  if (!GI)
    return;

  float BaseValue = 500.0f; // Standard plate value

  if (bIsLegendary) {
    BaseValue = 5000.0f; // Legendary 1-of-1 plates worth 10x
    UE_LOG(LogTemp, Warning, TEXT("PawnShop: LEGENDARY PLATE! %s"),
           *PlateNumber);
  }

  // Apply civil unrest multiplier
  float Multiplier = 1.0f + (GI->GlobalCivilUnrest * 0.5f);
  float FinalPayout = BaseValue * Multiplier;

  GI->AddFunds(FinalPayout);

  UE_LOG(LogTemp, Log, TEXT("PawnShop: Bought license plate '%s' for %f AXD"),
         *PlateNumber, FinalPayout);
}
