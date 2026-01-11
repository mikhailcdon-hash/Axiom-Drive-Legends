#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "NPCCharacter.generated.h"

UENUM(BlueprintType)
enum class ENPCBehaviorState : uint8 { Peaceful, Fleeing, Aggressive };

UCLASS()
class AXIOMDRIVELEGENDS_API ANPCCharacter : public ACharacter {
  GENERATED_BODY()

public:
  ANPCCharacter();

  /** Unique Social ID for relationship tracking */
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI Persona")
  FString SocialID;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI Persona")
  FString NPCName = "Unnamed NPC";

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI Persona")
  FString JobTitle = "Citizen";

  /** How much this NPC likes/haves the player (-1.0 to 1.0) */
  UPROPERTY(VisibleAnywhere, Category = "AI Persona")
  float RelationshipScore = 0.0f;

  /** NPCs known by this character (SocialID -> RelationshipType) */
  UPROPERTY(VisibleAnywhere, Category = "AI Persona")
  TMap<FString, FString> KnownNPCs;

  /** Mocks a call to Gemini 3 Pro to generate a response based on Persona */
  UFUNCTION(BlueprintCallable, Category = "AI Interaction")
  FString GenerateDialogue(FString PlayerInput);

  // --- RIOT LOGIC ---

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI Behavior")
  ENPCBehaviorState BehaviorState = ENPCBehaviorState::Peaceful;

  UFUNCTION(BlueprintCallable, Category = "AI Behavior")
  void SetBehaviorState(ENPCBehaviorState NewState);

  UFUNCTION(BlueprintCallable, Category = "AI Behavior")
  void JoinRiot(AActor *PoliceTarget);

  UFUNCTION(BlueprintCallable, Category = "AI Behavior")
  void ThrowProjectile(AActor *Target);

protected:
  virtual void BeginPlay() override;
};
