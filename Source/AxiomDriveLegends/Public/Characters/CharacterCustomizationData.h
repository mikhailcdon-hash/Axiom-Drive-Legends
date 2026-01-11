#pragma once

// clang-format off
#include "CoreMinimal.h"
#include "CharacterCustomizationData.generated.h"
// clang-format on

/** Gender options for character customization */
UENUM(BlueprintType)
enum class ECharacterGender : uint8 {
  Male UMETA(DisplayName = "Male"),
  Female UMETA(DisplayName = "Female"),
  NonBinary UMETA(DisplayName = "Non-Binary")
};

/** Body shape presets */
UENUM(BlueprintType)
enum class EBodyShape : uint8 {
  Muscular UMETA(DisplayName = "Muscular"),
  Athletic UMETA(DisplayName = "Athletic"),
  Average UMETA(DisplayName = "Average"),
  Slim UMETA(DisplayName = "Slim")
};

/** Hair length options */
UENUM(BlueprintType)
enum class EHairLength : uint8 {
  Short UMETA(DisplayName = "Short"),
  Medium UMETA(DisplayName = "Medium"),
  Long UMETA(DisplayName = "Long")
};

/**
 * Replicated character customization data
 * Contains all appearance settings for a player character
 */
USTRUCT(BlueprintType)
struct FCharacterCustomizationData {
  GENERATED_BODY()

  /** Character gender */
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Customization")
  ECharacterGender Gender = ECharacterGender::Male;

  /** Body physique (0.0 = Slim, 1.0 = Muscular) */
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Customization",
            meta = (ClampMin = "0.0", ClampMax = "1.0"))
  float BodyPhysique = 0.5f;

  /** Body shape preset */
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Customization")
  EBodyShape BodyShape = EBodyShape::Average;

  /** Hair style index (0-based, maps to available hair meshes) */
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Customization")
  int32 HairStyleIndex = 0;

  /** Hair length */
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Customization")
  EHairLength HairLength = EHairLength::Medium;

  /** Voice pitch (0.0 = Deep, 1.0 = High) */
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Customization",
            meta = (ClampMin = "0.0", ClampMax = "1.0"))
  float VoicePitch = 0.5f;

  /** Skin tone (0.0 = Light, 1.0 = Dark) */
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Customization",
            meta = (ClampMin = "0.0", ClampMax = "1.0"))
  float SkinTone = 0.5f;

  /** Player's chosen display name */
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Customization")
  FString PlayerName = TEXT("Player");

  /** Default constructor */
  FCharacterCustomizationData() {}

  /** Equality operator for comparison */
  bool operator==(const FCharacterCustomizationData &Other) const {
    return Gender == Other.Gender &&
           FMath::IsNearlyEqual(BodyPhysique, Other.BodyPhysique, 0.01f) &&
           BodyShape == Other.BodyShape &&
           HairStyleIndex == Other.HairStyleIndex &&
           HairLength == Other.HairLength &&
           FMath::IsNearlyEqual(VoicePitch, Other.VoicePitch, 0.01f) &&
           FMath::IsNearlyEqual(SkinTone, Other.SkinTone, 0.01f) &&
           PlayerName == Other.PlayerName;
  }

  bool operator!=(const FCharacterCustomizationData &Other) const {
    return !(*this == Other);
  }
};
