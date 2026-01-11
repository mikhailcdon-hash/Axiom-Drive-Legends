#include "System/PlatformEnforcer.h"
#include "Kismet/KismetSystemLibrary.h"

bool UPlatformEnforcer::CheckPlatform() {
  bool bIsMobile = false;

#if PLATFORM_ANDROID || PLATFORM_IOS
  bIsMobile = true;
#endif

  if (bIsMobile) {
    UE_LOG(LogTemp, Error,
           TEXT("CRITICAL: Mobile Platform Detected. Axiom Drive: Legends is "
                "strictly High-Fidelity Only. Aborting Launch."));

    // Force Quit
    FGenericPlatformMisc::RequestExit(false);
    return false;
  }

  UE_LOG(LogTemp, Log,
         TEXT("Platform Check Passed. Welcome to Axiom Drive: Legends."));
  return true;
}
