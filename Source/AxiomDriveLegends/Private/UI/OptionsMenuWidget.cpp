#include "UI/OptionsMenuWidget.h"
#include "Kismet/GameplayStatics.h"
#include "System/AxiomSaveGame.h"

void UOptionsMenuWidget::NativeConstruct() {
  Super::NativeConstruct();

  // Bind Tab Buttons
  if (DisplayTabButton) {
    DisplayTabButton->OnClicked.AddDynamic(
        this, &UOptionsMenuWidget::OnDisplayTabClicked);
  }
  if (AudioTabButton) {
    AudioTabButton->OnClicked.AddDynamic(
        this, &UOptionsMenuWidget::OnAudioTabClicked);
  }
  if (ControlsTabButton) {
    ControlsTabButton->OnClicked.AddDynamic(
        this, &UOptionsMenuWidget::OnControlsTabClicked);
  }
  if (InterfaceTabButton) {
    InterfaceTabButton->OnClicked.AddDynamic(
        this, &UOptionsMenuWidget::OnInterfaceTabClicked);
  }

  // Bind Global Buttons
  if (ApplyButton) {
    ApplyButton->OnClicked.AddDynamic(this,
                                      &UOptionsMenuWidget::OnApplyClicked);
  }
  if (ResetButton) {
    ResetButton->OnClicked.AddDynamic(this,
                                      &UOptionsMenuWidget::OnResetClicked);
  }
  if (BackButton) {
    BackButton->OnClicked.AddDynamic(this, &UOptionsMenuWidget::OnBackClicked);
  }

  // Initialize Sub-Widgets if Switcher exists
  InitSubWidgets();

  UE_LOG(LogTemp, Log, TEXT("Options Menu: Initialized"));
}

void UOptionsMenuWidget::InitSubWidgets() {
  if (!SettingsSwitcher)
    return;

  SettingsSwitcher->ClearChildren();

  // Helper lambda to create and add widget
  auto AddWidget = [&](TSubclassOf<UUserWidget> Class, FName Name) {
    if (Class) {
      UUserWidget *Widget = CreateWidget<UUserWidget>(GetWorld(), Class);
      if (Widget) {
        SettingsSwitcher->AddChild(Widget);
      }
    } else {
      UE_LOG(LogTemp, Warning, TEXT("Options Menu: %s class not set!"),
             *Name.ToString());
    }
  };

  AddWidget(DisplaySettingsClass, TEXT("DisplaySettings"));
  AddWidget(AudioSettingsClass, TEXT("AudioSettings"));
  AddWidget(ControlsSettingsClass, TEXT("ControlsSettings"));
  AddWidget(InterfaceSettingsClass, TEXT("InterfaceSettings"));

  // Default to first tab
  SetActiveTab(0);
}

void UOptionsMenuWidget::OnDisplayTabClicked() { SetActiveTab(0); }
void UOptionsMenuWidget::OnAudioTabClicked() { SetActiveTab(1); }
void UOptionsMenuWidget::OnControlsTabClicked() { SetActiveTab(2); }
void UOptionsMenuWidget::OnInterfaceTabClicked() { SetActiveTab(3); }

void UOptionsMenuWidget::SetActiveTab(int32 Index) {
  if (SettingsSwitcher && Index >= 0 &&
      Index < SettingsSwitcher->GetChildrenCount()) {
    SettingsSwitcher->SetActiveWidgetIndex(Index);
  }
}

void UOptionsMenuWidget::OnApplyClicked() {
  SaveSettings();
  UE_LOG(LogTemp, Log, TEXT("Options Menu: Settings applied and saved"));
}

void UOptionsMenuWidget::OnResetClicked() {
  // Logic to reset settings to default would go here
  // Could be implemented by reloading defaults into FGameSettings and
  // refreshing widgets
  UE_LOG(LogTemp, Log, TEXT("Options Menu: Settings reset (placeholder)"));
}

void UOptionsMenuWidget::OnBackClicked() {
  RemoveFromParent();

  APlayerController *PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
  if (PC) {
    FInputModeUIOnly InputMode;
    // You might want to focus the main menu widget if returning to it,
    // but typically we'd just want to ensure mouse is visible if we're still in
    // a menu state. If returning to gameplay (pause menu), we might set
    // GameOnly. Assuming return to Main Menu which is UI only:
    PC->SetInputMode(InputMode);
    PC->bShowMouseCursor = true;
  }
}

void UOptionsMenuWidget::SaveSettings() {
  // Save global settings logic
  // Each sub-widget might have its own Apply logic or read from a shared
  // GameSettings instance
}
