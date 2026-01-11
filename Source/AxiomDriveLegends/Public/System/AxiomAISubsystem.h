#pragma once

// clang-format off
#include "CoreMinimal.h"
#include "Http.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "AxiomAISubsystem.generated.h"
// clang-format on

DECLARE_DYNAMIC_DELEGATE_OneParam(FOnAIAnalysisComplete, const FString &,
                                  ResponseData);

/**
 * Subsystem for handling asynchronous AI analysis requests via a secure relay.
 */
UCLASS()
class AXIOMDRIVELEGENDS_API UAxiomAISubsystem : public UGameInstanceSubsystem {
  GENERATED_BODY()

public:
  virtual void Initialize(FSubsystemCollectionBase &Collection) override;

  /** Sends a structured data request to the AI relay server */
  UFUNCTION(BlueprintCallable, Category = "AI|Integration")
  void RequestAnalysis(const FString &SerializedData,
                       FOnAIAnalysisComplete OnComplete);

protected:
  /** Callback for when the HTTP request completes */
  void OnAnalysisResponse(FHttpRequestPtr Request, FHttpResponsePtr Response,
                          bool bWasSuccessful, FOnAIAnalysisComplete Callback);

private:
  FString RelayServerURL = TEXT("https://api.axiom-relay.internal/v1/analyze");

  /** Simple cache for recent analysis results to save API costs */
  UPROPERTY()
  TMap<FString, FString> AnalysisCache;

  bool bIsRateLimited = false;
};
