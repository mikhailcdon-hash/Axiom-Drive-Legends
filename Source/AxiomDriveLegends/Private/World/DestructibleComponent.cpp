#include "World/DestructibleComponent.h"
#include "Kismet/GameplayStatics.h"
#include "System/AxiomGameInstance.h"
#include "System/AxiomPoliceSubsystem.h"
#include "System/AxiomWorldMemorySubsystem.h"

UDestructibleComponent::UDestructibleComponent() {
  PrimaryComponentTick.bCanEverTick = true;
}

void UDestructibleComponent::BeginPlay() {
  Super::BeginPlay();

  UAxiomWorldMemorySubsystem *Memory =
      GetWorld()->GetSubsystem<UAxiomWorldMemorySubsystem>();
  if (Memory && !PersistenceID.IsEmpty()) {
    Health = Memory->GetSavedBuildingHealth(PersistenceID);
    if (Health <= 0.0f) {
      bIsDestroyed = true;
      // Trigger visual destruction without reporting crime again
      OnHealthChanged.Broadcast(0.0f);
    }
  } else {
    Health = MaxHealth;
  }
}

void UDestructibleComponent::TickComponent(
    float DeltaTime, ELevelTick TickType,
    FActorComponentTickFunction *ThisTickFunction) {
  Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

  // Slow reconstruction over time (e.g. 1% every 5 minutes)
  if (Health < MaxHealth) {
    Health = FMath::Min(Health + (MaxHealth * 0.0001f * DeltaTime), MaxHealth);
    if (bIsDestroyed && Health > 5.0f) {
      bIsDestroyed = false; // Rebuilt!
    }

    UAxiomWorldMemorySubsystem *Memory =
        GetWorld()->GetSubsystem<UAxiomWorldMemorySubsystem>();
    if (Memory && !PersistenceID.IsEmpty()) {
      Memory->RegisterBuildingDamage(PersistenceID, Health);
    }
  }
}

void UDestructibleComponent::TakeDestructionDamage(float Amount,
                                                   AActor *Causer) {
  if (bIsDestroyed)
    return;

  Health = FMath::Max(Health - Amount, 0.0f);
  OnHealthChanged.Broadcast(Health / MaxHealth);

  if (Health <= 0.0f) {
    HandleDestruction(Causer);
  }
}

void UDestructibleComponent::HandleDestruction(AActor *Causer) {
  bIsDestroyed = true;
  OnDestroyed.Broadcast(Causer, Tier);

  UAxiomPoliceSubsystem *Police = UGameplayStatics::GetGameInstance(this)
                                      ->GetSubsystem<UAxiomPoliceSubsystem>();

  UE_LOG(LogTemp, Warning,
         TEXT("Destruction: Object of Tier %d destroyed by %s"), (uint8)Tier,
         Causer ? *Causer->GetName() : TEXT("Unknown"));

  // Check if causer is player to report crime
  APawn *PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
  if (Causer == PlayerPawn || (Causer && Causer->GetOwner() == PlayerPawn)) {
    if (Police) {
      // Logic: Report property damage
      Police->ReportPropertyDamage(BaseRepairCost, (uint8)Tier);

      // Temporary: Escalate wanted level directly based on tier
      ECrimeSeverity Severity = ECrimeSeverity::Minor;
      if (Tier == EDestructionTier::Medium)
        Severity = ECrimeSeverity::Moderate;
      else if (Tier >= EDestructionTier::High)
        Severity = ECrimeSeverity::Major;

      Police->ReportPlayerAction(Severity, true, TEXT("Property Damage"));
    }
  }

  // Physics & Chaos: Check for collateral damage
  TArray<FOverlapResult> Overlaps;
  FCollisionShape Sphere =
      FCollisionShape::MakeSphere(500.0f); // 5m radius debris impact
  FCollisionQueryParams Params;
  Params.AddIgnoredActor(GetOwner());
  Params.AddIgnoredActor(Causer);

  if (GetWorld()->OverlapMultiByChannel(
          Overlaps, GetOwner()->GetActorLocation(), FQuat::Identity,
          ECC_WorldDynamic, Sphere, Params)) {
    for (const FOverlapResult &Overlap : Overlaps) {
      AActor *Victim = Overlap.GetActor();
      if (Victim && Victim != PlayerPawn) {
        UE_LOG(LogTemp, Warning, TEXT("Destruction: Collateral damage hit %s"),
               *Victim->GetName());

        if (Police) {
          // Report collateral based on victim type
          FString CollateralReason = TEXT("Collateral Damage: NPC Injury");
          Police->ReportPlayerAction(ECrimeSeverity::Moderate, true,
                                     CollateralReason);
        }
      }
    }
  }

  // Logic: Spawn debris, play FX via Blueprint binding
}
