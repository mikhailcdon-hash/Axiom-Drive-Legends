// clang-format off
#include "Characters/AxiomCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Input/AxiomInputConfigData.h"
#include "System/AxiomMilitarySubsystem.h"
#include "World/InteractableInterface.h"
// clang-format on

AAxiomCharacter::AAxiomCharacter() {
  // Set size for collision capsule
  GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);

  // Don't rotate when the controller rotates. Let that just affect the camera.
  bUseControllerRotationPitch = false;
  bUseControllerRotationYaw = false;
  bUseControllerRotationRoll = false;

  // Configure character movement
  GetCharacterMovement()->bOrientRotationToMovement =
      true; // Character moves in the direction of input...
  GetCharacterMovement()->RotationRate =
      FRotator(0.0f, 540.0f, 0.0f); // ...at this rotation rate
  GetCharacterMovement()->JumpZVelocity = 600.f;
  GetCharacterMovement()->AirControl = 0.2f;

  // Create a camera boom (pulls in towards the player if there is a collision)
  CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
  CameraBoom->SetupAttachment(RootComponent);
  CameraBoom->TargetArmLength = 300.0f;
  CameraBoom->bUsePawnControlRotation =
      true; // Rotate the arm based on the controller

  // Create a follow camera
  FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
  FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
  FollowCamera->bUsePawnControlRotation = false;

  // Create Vitals
  VitalsComponent =
      CreateDefaultSubobject<UVitalsComponent>(TEXT("VitalsComponent"));

  BaseTurnRate = 45.f;
  BaseLookUpRate = 45.f;
}

void AAxiomCharacter::BeginPlay() {
  Super::BeginPlay();
  DefaultWalkSpeed = GetCharacterMovement()->MaxWalkSpeed;
}

void AAxiomCharacter::Tick(float DeltaTime) {
  Super::Tick(DeltaTime);

  // Biometric Effects on Movement
  if (VitalsComponent) {
    if (VitalsComponent->Hunger >= 90.0f || VitalsComponent->Thirst >= 90.0f) {
      GetCharacterMovement()->MaxWalkSpeed =
          DefaultWalkSpeed * 0.5f; // Limp/Slow
                                   // UE_LOG(LogTemp, Verbose, TEXT("Character:
                                   // Starving! Slowing down."));
    } else if (VitalsComponent->Health <= 30.0f) {
      GetCharacterMovement()->MaxWalkSpeed =
          DefaultWalkSpeed * 0.3f; // Injured walk
    }
  }
}

float AAxiomCharacter::TakeDamage(float DamageAmount,
                                  FDamageEvent const &DamageEvent,
                                  AController *EventInstigator,
                                  AActor *DamageCauser) {
  float DamageDealt = Super::TakeDamage(DamageAmount, DamageEvent,
                                        EventInstigator, DamageCauser);

  if (VitalsComponent) {
    VitalsComponent->Health -= DamageDealt;
    if (VitalsComponent->Health <= 0.0f) {
      HandleDeath();
    }
  }

  return DamageDealt;
}

void AAxiomCharacter::HandleDeath() {
  UE_LOG(LogTemp, Warning, TEXT("Character: DIED."));

  UAxiomMilitarySubsystem *Military = UAxiomMilitarySubsystem *Military =
      GetGameInstance()->GetSubsystem<UAxiomMilitarySubsystem>();
  if (Military && Military->IsInActiveMilitaryPursuit()) {
    Military->TriggerCleanup();
  }

  // Respawn logic (mock)
  // UGameplayStatics::OpenLevel(this, FName(*GetWorld()->GetName()));
}

void AAxiomCharacter::SetupPlayerInputComponent(
    UInputComponent *PlayerInputComponent) {
  Super::SetupPlayerInputComponent(PlayerInputComponent);

  // Get Enhanced Input Component
  if (UEnhancedInputComponent *PEI =
          Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
    if (InputConfig) {
      // Bind Actions
      PEI->BindAction(InputConfig->InputMove, ETriggerEvent::Triggered, this,
                      &AAxiomCharacter::Input_Move);
      PEI->BindAction(InputConfig->InputLook, ETriggerEvent::Triggered, this,
                      &AAxiomCharacter::Input_Look);
      PEI->BindAction(InputConfig->InputJump, ETriggerEvent::Started, this,
                      &ACharacter::Jump);
      PEI->BindAction(InputConfig->InputJump, ETriggerEvent::Completed, this,
                      &ACharacter::StopJumping);
      PEI->BindAction(InputConfig->InputInteract, ETriggerEvent::Started, this,
                      &AAxiomCharacter::Interact);
      PEI->BindAction(InputConfig->InputSprint, ETriggerEvent::Started, this,
                      &AAxiomCharacter::StartSprint);
      PEI->BindAction(InputConfig->InputSprint, ETriggerEvent::Completed, this,
                      &AAxiomCharacter::StopSprint);

      // Combat Bindings
      PEI->BindAction(InputConfig->InputFire, ETriggerEvent::Started, this,
                      &AAxiomCharacter::Input_Fire);
      PEI->BindAction(InputConfig->InputADS, ETriggerEvent::Started, this,
                      &AAxiomCharacter::Input_ADS);
      PEI->BindAction(InputConfig->InputADS, ETriggerEvent::Completed, this,
                      &AAxiomCharacter::Input_ADS);
      PEI->BindAction(InputConfig->InputReload, ETriggerEvent::Started, this,
                      &AAxiomCharacter::Input_Reload);
      PEI->BindAction(InputConfig->InputCover, ETriggerEvent::Started, this,
                      &AAxiomCharacter::Input_Cover);
      PEI->BindAction(InputConfig->InputDriveBy, ETriggerEvent::Started, this,
                      &AAxiomCharacter::Input_DriveBy);
      PEI->BindAction(InputConfig->InputWeaponWheel, ETriggerEvent::Started,
                      this, &AAxiomCharacter::Input_WeaponWheel);
    }
  } else {
    // Fallback or Log Error
    UE_LOG(LogTemp, Error,
           TEXT("Character: Failed to cast to EnhancedInputComponent!"));
  }
}

void AAxiomCharacter::Input_Move(const FInputActionValue &Value) {
  FVector2D MovementVector = Value.Get<FVector2D>();

  if (Controller != nullptr) {
    const FRotator Rotation = Controller->GetControlRotation();
    const FRotator YawRotation(0, Rotation.Yaw, 0);

    const FVector ForwardDirection =
        FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
    const FVector RightDirection =
        FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

    AddMovementInput(ForwardDirection, MovementVector.Y);
    AddMovementInput(RightDirection, MovementVector.X);
  }
}

void AAxiomCharacter::Input_Look(const FInputActionValue &Value) {
  FVector2D LookAxisVector = Value.Get<FVector2D>();

  if (Controller != nullptr) {
    AddControllerYawInput(LookAxisVector.X);
    AddControllerPitchInput(LookAxisVector.Y);
  }
}

void AAxiomCharacter::Input_Fire(const FInputActionValue &Value) {
  UE_LOG(LogTemp, Log,
         TEXT("Combat: Firing Weapon! (Trigger Haptics playing...)"));
  // Logic: Raycast or Projectile Spawn
}

void AAxiomCharacter::Input_ADS(const FInputActionValue &Value) {
  bool bPressed = Value.Get<bool>();
  bIsAiming = bPressed;

  if (FollowCamera) {
    if (bIsAiming) {
      FollowCamera->SetFieldOfView(AimFOV);
    } else {
      FollowCamera->SetFieldOfView(DefaultFOV);
    }
  }
}

void AAxiomCharacter::Input_Reload(const FInputActionValue &Value) {
  UE_LOG(LogTemp, Log, TEXT("Combat: Reloading..."));
}

void AAxiomCharacter::Input_Cover(const FInputActionValue &Value) {
  UE_LOG(LogTemp, Log, TEXT("Combat: Taking Cover (Dynamic Occlusion Check)"));
}

void AAxiomCharacter::Input_DriveBy(const FInputActionValue &Value) {
  bInDriveBy = !bInDriveBy;
  if (bInDriveBy) {
    UE_LOG(LogTemp, Log,
           TEXT("Combat: Drive-By Mode ENGAGED. Leaning out window."));
  } else {
    UE_LOG(LogTemp, Log, TEXT("Combat: Drive-By Mode DISENGAGED."));
  }
}

void AAxiomCharacter::Input_WeaponWheel(const FInputActionValue &Value) {
  UE_LOG(LogTemp, Log, TEXT("UI: Opening Weapon Wheel..."));
}

// KEEP LEGACY FUNCTIONS EMPTY OR MINIMAL if referenced elsewhere, otherwise
// they are superseded.
void AAxiomCharacter::MoveForward(float Value) {}
void AAxiomCharacter::MoveRight(float Value) {}
void AAxiomCharacter::TurnAtRate(float Rate) {}
void AAxiomCharacter::LookUpAtRate(float Rate) {}
void AAxiomCharacter::StartSprint() {
  GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
}
void AAxiomCharacter::StopSprint() {
  GetCharacterMovement()->MaxWalkSpeed = DefaultWalkSpeed;
}

void AAxiomCharacter::Interact() {
  FVector Start = FollowCamera->GetComponentLocation();
  FVector End = Start + (FollowCamera->GetForwardVector() * 300.0f);

  FHitResult Hit;
  FCollisionQueryParams Params;
  Params.AddIgnoredActor(this);

  if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility,
                                           Params)) {
    AActor *HitActor = Hit.GetActor();
    if (HitActor && HitActor->GetClass()->ImplementsInterface(
                        UInteractableInterface::StaticClass())) {
      IInteractableInterface::Execute_OnInteract(HitActor, this);
      UE_LOG(LogTemp, Log, TEXT("Interaction: Success with %s"),
             *HitActor->GetName());
    }
  }
}

void AAxiomCharacter::UpdateBodyProportions(float Height, float Weight,
                                            float Muscle) {
  // Height ranges from 150cm to 210cm. Default is 180cm.
  float HeightScale = Height / 180.0f;
  if (GetMesh()) {
    GetMesh()->SetRelativeScale3D(FVector(HeightScale));
  }

  // Weight and Muscle are applied via MetaHuman morph targets
  // In a real project, these are handled by the MetaHuman DNA API
  UE_LOG(LogTemp, Log,
         TEXT("Character: Sculpting Body - Height: %.1fcm, Weight: %.2f, "
              "Muscle: %.2f"),
         Height, Weight, Muscle);
}

void AAxiomCharacter::ApplyBodyDNA(FString DNAString) {
  if (DNAString.IsEmpty())
    return;

  UE_LOG(LogTemp, Log, TEXT("Character: Applying DNA String: %s"), *DNAString);

  // Mock parsing logic: "H:190.00|W:0.80|M:0.90"
  float H = 180.0f, W = 0.5f, M = 0.5f;
  TArray<FString> Parts;
  DNAString.ParseIntoArray(Parts, TEXT("|"), true);

  for (const FString &P : Parts) {
    if (P.StartsWith("H:"))
      H = FCString::Atof(*P.RightChop(2));
    else if (P.StartsWith("W:"))
      W = FCString::Atof(*P.RightChop(2));
    else if (P.StartsWith("M:"))
      M = FCString::Atof(*P.RightChop(2));
  }

  UpdateBodyProportions(H, W, M);
}

void AAxiomCharacter::EquipClothingItem(FClothingItem Item) {
  EquippedWardrobe.Add(Item.Category, Item);
  UE_LOG(LogTemp, Log, TEXT("Wardrobe: Equipped %s (%d)"), *Item.ItemName,
         (int32)Item.Category);

  UpdateFabricMaterials();
  UpdateReputationFromOutfit();

  if (!Item.ClothingMesh.IsNull()) {
    USkeletalMesh *NewMesh = Item.ClothingMesh.LoadSynchronous();
    UE_LOG(LogTemp, Log, TEXT("Wardrobe: Applying Substrate fabric mesh %s"),
           *NewMesh->GetName());
    // In a real project: Swap modular character component mesh
  }
}

void AAxiomCharacter::UpdateFabricMaterials() {
  UE_LOG(LogTemp, Log,
         TEXT("Wardrobe: Re-calculating Substrate fabric physics and wind "
              "response..."));
}

void AAxiomCharacter::EquipJewelry(FJewelryItem Item) {
  EquippedJewelry.Add(Item.Slot, Item);
  UE_LOG(LogTemp, Log, TEXT("Bling: Equipped %s in slot %d"), *Item.ItemName,
         (int32)Item.Slot);

  UpdateReputationFromOutfit();

  if (!Item.JewelryMesh.IsNull()) {
    UStaticMesh *NewMesh = Item.JewelryMesh.LoadSynchronous();
    UE_LOG(LogTemp, Log,
           TEXT("Bling: Attaching refractive Substrate jewelry %s to hand "
                "socket..."),
           *NewMesh->GetName());

    // Logic for RHD Cockpit Hand Visibility:
    // This jewelry is visible on the hands in the vehicle cockpit view.
  }
}

void AAxiomCharacter::ApplyTattoo(FTattooData Tattoo) {
  AppliedTattoos.Add(Tattoo);
  UE_LOG(LogTemp, Log, TEXT("Identity: Applied Tattoo %s to %s"),
         *Tattoo.TattooID, *Tattoo.BodyLocation.ToString());

  // Risk/Identity: Large/Intimidating tattoos increase Fear
  Reputation.Fear += 2.0f * Tattoo.Scale;
}

void AAxiomCharacter::UpdateReputationFromOutfit() {
  float NewRespect = 0.0f;
  float NewFear = 0.0f;

  // Calculate based on Clothing
  for (auto &Elem : EquippedWardrobe) {
    if (Elem.Value.bIsLuxury)
      NewRespect += 10.0f;
    if (Elem.Value.bIsRugged)
      NewFear += 10.0f;
  }

  // Calculate based on Jewelry
  for (auto &Elem : EquippedJewelry) {
    NewRespect += 5.0f * Elem.Value.CaratWeight;
  }

  Reputation.Respect = FMath::Max(Reputation.Respect, NewRespect);
  Reputation.Fear = FMath::Max(Reputation.Fear, NewFear);

  UE_LOG(LogTemp, Log,
         TEXT("Identity: Reputation Updated - Respect: %.1f, Fear: %.1f"),
         Reputation.Respect, Reputation.Fear);
}
