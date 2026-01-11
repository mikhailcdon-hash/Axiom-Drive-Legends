#pragma once

#include "CoreMinimal.h"
#include "GameSettings.generated.h"

/** Window mode options */
UENUM(BlueprintType)
enum class EWindowModeType : uint8 {
  Fullscreen UMETA(DisplayName = "Fullscreen"),
  WindowedFullscreen UMETA(DisplayName = "Windowed Fullscreen"),
  Windowed UMETA(DisplayName = "Windowed")
};

/** Graphics quality presets */
UENUM(BlueprintType)
enum class EGraphicsQuality : uint8 {
  Low UMETA(DisplayName = "Low"),
  Medium UMETA(DisplayName = "Medium"),
  High UMETA(DisplayName = "High"),
  Ultra UMETA(DisplayName = "Ultra"),
  Custom UMETA(DisplayName = "Custom")
};

/** Colorblind modes */
UENUM(BlueprintType)
enum class EColorblindMode : uint8 {
  None UMETA(DisplayName = "None"),
  Protanopia UMETA(DisplayName = "Protanopia (Red-Weak)"),
  Deuteranopia UMETA(DisplayName = "Deuteranopia (Green-Weak)"),
  Tritanopia UMETA(DisplayName = "Tritanopia (Blue-Weak)")
};

/**
 * Comprehensive game settings structure
 */
USTRUCT(BlueprintType)
struct FGameSettings {
  GENERATED_BODY()

  // --- Display Settings ---

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Display")
  FIntPoint Resolution = FIntPoint(1920, 1080);

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Display")
  EWindowModeType WindowMode = EWindowModeType::WindowedFullscreen;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Display")
  EGraphicsQuality GraphicsQuality = EGraphicsQuality::High;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Display")
  int32 FPSLimit = 0; // 0 = Unlimited

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Display")
  bool bVSync = false;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Display",
            meta = (ClampMin = "0.5", ClampMax = "2.0"))
  float Gamma = 1.0f; // Reuse for brightness

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Display")
  EColorblindMode ColorblindMode = EColorblindMode::None;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Display")
  bool bEnableAIUpscaling = false; // Placeholder

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Display")
  FString SubtitleLanguage = TEXT("en");

  // --- Audio Settings ---

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio",
            meta = (ClampMin = "0.0", ClampMax = "1.0"))
  float MasterVolume = 1.0f;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio",
            meta = (ClampMin = "0.0", ClampMax = "1.0"))
  float MusicVolume = 1.0f;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio",
            meta = (ClampMin = "0.0", ClampMax = "1.0"))
  float SFXVolume = 1.0f;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio",
            meta = (ClampMin = "0.0", ClampMax = "1.0"))
  float VoiceChatVolume = 1.0f;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
  FString AudioOutputDeviceId;

  // --- Controls Settings ---

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Controls",
            meta = (ClampMin = "0.1", ClampMax = "5.0"))
  float MouseSensitivityX = 1.0f;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Controls",
            meta = (ClampMin = "0.1", ClampMax = "5.0"))
  float MouseSensitivityY = 1.0f;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Controls",
            meta = (ClampMin = "0.1", ClampMax = "5.0"))
  float ControllerSensitivity = 1.0f;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Controls",
            meta = (ClampMin = "0.1", ClampMax = "5.0"))
  float SteeringWheelSensitivity = 1.0f;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Controls")
  bool bInvertYAxis = false;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Controls")
  bool bToggleSprint = false; // false = Hold, true = Toggle

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Controls")
  bool bToggleCrouch = false;

  // --- Interface Settings ---

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interface")
  bool bShowMiniMap = true;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interface")
  bool bShowFPSCounter = false;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interface")
  bool bShowQuestTracker = true;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interface")
  bool bShowCrosshair = true;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interface",
            meta = (ClampMin = "0.0", ClampMax = "1.0"))
  float HUDOpacity = 1.0f;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interface")
  int32 SubtitleSize = 1; // 0=Small, 1=Medium, 2=Large

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interface")
  bool bShowSpeakerNames = true;

  FGameSettings() {}
};
