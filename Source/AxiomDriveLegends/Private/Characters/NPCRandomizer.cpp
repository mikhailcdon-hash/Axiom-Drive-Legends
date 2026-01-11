#include "Characters/NPCRandomizer.h"
#include "Kismet/KismetMathLibrary.h"

// Static name arrays for randomization
TArray<FString> UNPCRandomizer::FirstNames = {
    TEXT("Alex"),  TEXT("Jordan"), TEXT("Taylor"), TEXT("Morgan"),
    TEXT("Casey"), TEXT("Riley"),  TEXT("Avery"),  TEXT("Quinn"),
    TEXT("Sage"),  TEXT("River")};

TArray<FString> UNPCRandomizer::LastNames = {
    TEXT("Smith"),     TEXT("Johnson"), TEXT("Williams"), TEXT("Brown"),
    TEXT("Jones"),     TEXT("Garcia"),  TEXT("Martinez"), TEXT("Davis"),
    TEXT("Rodriguez"), TEXT("Wilson")};

UNPCRandomizer::UNPCRandomizer() { PrimaryComponentTick.bCanEverTick = false; }

void UNPCRandomizer::BeginPlay() {
  Super::BeginPlay();
  GenerateUniqueNPC();
}

void UNPCRandomizer::GenerateUniqueNPC() {
  GenerateSocialHash();
  RandomizeDNA();
  RandomizeClothing();
  GenerateName();

  UE_LOG(LogTemp, Log, TEXT("NPC Generated: %s (Hash: %s)"), *NPCName,
         *SocialHash);
}

void UNPCRandomizer::GenerateSocialHash() {
  // Create unique hash using timestamp + random seed
  int64 Timestamp = FDateTime::Now().GetTicks();
  int32 RandomSeed = FMath::RandRange(0, 999999);

  SocialHash = FString::Printf(TEXT("NPC-%lld-%06d"), Timestamp, RandomSeed);
}

void UNPCRandomizer::RandomizeDNA() {
  // MetaHuman DNA parameters (mock implementation)
  // In real implementation, these would map to MetaHuman DNA system

  DNAParameters.Empty();

  // Facial structure
  DNAParameters.Add(TEXT("FaceWidth"), FMath::FRandRange(0.0f, 1.0f));
  DNAParameters.Add(TEXT("FaceHeight"), FMath::FRandRange(0.0f, 1.0f));
  DNAParameters.Add(TEXT("CheekboneHeight"), FMath::FRandRange(0.0f, 1.0f));
  DNAParameters.Add(TEXT("JawWidth"), FMath::FRandRange(0.0f, 1.0f));

  // Eyes
  DNAParameters.Add(TEXT("EyeSize"), FMath::FRandRange(0.0f, 1.0f));
  DNAParameters.Add(TEXT("EyeSpacing"), FMath::FRandRange(0.0f, 1.0f));

  // Nose
  DNAParameters.Add(TEXT("NoseWidth"), FMath::FRandRange(0.0f, 1.0f));
  DNAParameters.Add(TEXT("NoseHeight"), FMath::FRandRange(0.0f, 1.0f));

  // Mouth
  DNAParameters.Add(TEXT("MouthWidth"), FMath::FRandRange(0.0f, 1.0f));
  DNAParameters.Add(TEXT("LipThickness"), FMath::FRandRange(0.0f, 1.0f));

  // Body
  DNAParameters.Add(TEXT("BodyHeight"), FMath::FRandRange(0.0f, 1.0f));
  DNAParameters.Add(TEXT("BodyWeight"), FMath::FRandRange(0.0f, 1.0f));

  UE_LOG(LogTemp, Verbose, TEXT("NPC DNA: Generated %d parameters"),
         DNAParameters.Num());
}

void UNPCRandomizer::RandomizeClothing() {
  ClothingColors.Empty();

  // Generate 3-5 random colors for clothing pieces
  int32 NumColors = FMath::RandRange(3, 5);
  for (int32 i = 0; i < NumColors; i++) {
    FLinearColor RandomColor(FMath::FRandRange(0.0f, 1.0f),
                             FMath::FRandRange(0.0f, 1.0f),
                             FMath::FRandRange(0.0f, 1.0f), 1.0f);
    ClothingColors.Add(RandomColor);
  }
}

void UNPCRandomizer::GenerateName() {
  if (FirstNames.Num() > 0 && LastNames.Num() > 0) {
    FString FirstName = FirstNames[FMath::RandRange(0, FirstNames.Num() - 1)];
    FString LastName = LastNames[FMath::RandRange(0, LastNames.Num() - 1)];

    NPCName = FString::Printf(TEXT("%s %s"), *FirstName, *LastName);
  } else {
    NPCName = TEXT("Unknown Citizen");
  }
}
