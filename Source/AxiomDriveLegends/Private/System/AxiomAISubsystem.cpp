// clang-format off
#include "System/AxiomAISubsystem.h"
#include "HttpModule.h"
#include "Interfaces/IHttpResponse.h"
// clang-format on

void UAxiomAISubsystem::Initialize(FSubsystemCollectionBase &Collection) {
  Super::Initialize(Collection);
  UE_LOG(LogTemp, Log,
         TEXT("AISubsystem: Initialized secure relay connection."));
}

void UAxiomAISubsystem::RequestAnalysis(const FString &SerializedData,
                                        FOnAIAnalysisComplete OnComplete) {
  if (bIsRateLimited) {
    OnComplete.ExecuteIfBound(
        TEXT("{\"error\": \"Rate limited\", \"fallback\": true}"));
    return;
  }

  // Check Cache
  if (AnalysisCache.Contains(SerializedData)) {
    OnComplete.ExecuteIfBound(AnalysisCache[SerializedData]);
    return;
  }

  TSharedRef<IHttpRequest, ESPMode::ThreadSafe> Request =
      FHttpModule::Get().CreateRequest();
  Request->OnProcessRequestComplete().BindUObject(
      this, &UAxiomAISubsystem::OnAnalysisResponse, OnComplete);

  Request->SetURL(RelayServerURL);
  Request->SetVerb(TEXT("POST"));
  Request->SetHeader(TEXT("Content-Type"), TEXT("application/json"));
  Request->SetContentAsString(SerializedData);

  Request->ProcessRequest();
}

void UAxiomAISubsystem::OnAnalysisResponse(FHttpRequestPtr Request,
                                           FHttpResponsePtr Response,
                                           bool bWasSuccessful,
                                           FOnAIAnalysisComplete Callback) {
  if (bWasSuccessful && Response.IsValid() &&
      EHttpResponseCodes::IsOk(Response->GetResponseCode())) {
    FString Content = Response->GetContentAsString();

    // Cache the successful result
    // AnalysisCache.Add(Request->GetContentAsString(), Content); // Content is
    // raw JSON

    Callback.ExecuteIfBound(Content);
    UE_LOG(LogTemp, Log, TEXT("AISubsystem: Analysis received successfully."));
  } else {
    UE_LOG(LogTemp, Warning,
           TEXT("AISubsystem: Analysis request failed. Falling back to "
                "deterministic logic."));
    Callback.ExecuteIfBound(
        TEXT("{\"status\": \"fallback\", \"reason\": \"API_UNAVAILABLE\"}"));
  }
}
