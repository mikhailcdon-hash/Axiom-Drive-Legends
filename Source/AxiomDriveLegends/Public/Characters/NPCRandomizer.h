#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "NPCRandomizer.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class AXIOMDRIVELEGENDS_API UNPCRandomizer : public UActorComponent {
  GENERATED_BODY()

public:
  UNPCRandomizer();

  UPROPERTY(BlueprintReadOnly, Category = "NPC Identity")
  FString SocialHash;

  UPROPERTY(BlueprintReadOnly, Category = "NPC Identity")
  FString NPCName;

  UPROPERTY(BlueprintReadOnly, Category = "NPC Appearance")
  TMap<FString, float> DNAParameters;

  UPROPERTY(EditDefaultsOnly, Category = "NPC Appearance")
  TArray<FLinearColor> ClothingColors;

  UFUNCTION(BlueprintCallable, Category = "NPC")
  void GenerateUniqueNPC();

  UFUNCTION(BlueprintCallable, Category = "NPC")
  FString GetSocialHash() const { return SocialHash; }

protected:
  virtual void BeginPlay() override;

private:
  void GenerateSocialHash();
  void RandomizeDNA();
  void RandomizeClothing();
  void GenerateName();

  static TArray<FString> FirstNames;
  static TArray<FString> LastNames;
};
