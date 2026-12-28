#include "ArcticPauseWidget.h"

#include "ArcticPlayerCharacter.h"
#include "Components/BackgroundBlur.h"
#include "Components/Border.h"
#include "Components/Button.h"
#include "Components/Overlay.h"
#include "Components/OverlaySlot.h"
#include "Components/SizeBox.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Blueprint/WidgetTree.h"
#include "Styling/CoreStyle.h"

void UArcticPauseWidget::NativeConstruct()
{
    Super::NativeConstruct();
    BuildMainMenu();
}

UButton* UArcticPauseWidget::AddMenuButton(UVerticalBox* Parent, const FText& Label)
{
    if (!Parent || !WidgetTree)
    {
        return nullptr;
    }

    UButton* Button = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass());
    UTextBlock* Text = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
    Text->SetText(Label);
    Text->SetJustification(ETextJustify::Center);
    Text->SetColorAndOpacity(FSlateColor(FLinearColor(0.92f, 0.95f, 1.0f)));
    Button->AddChild(Text);

    if (UVerticalBoxSlot* Slot = Parent->AddChildToVerticalBox(Button))
    {
        Slot->SetPadding(FMargin(0.0f, 7.0f));
        Slot->SetHorizontalAlignment(HAlign_Fill);
    }
    return Button;
}

void UArcticPauseWidget::BuildMainMenu()
{
    if (!WidgetTree)
    {
        return;
    }

    UOverlay* Root = WidgetTree->ConstructWidget<UOverlay>(UOverlay::StaticClass());
    WidgetTree->RootWidget = Root;

    UBorder* Panel = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass());
    Panel->SetBrushColor(FLinearColor(0.025f, 0.035f, 0.05f, 0.94f));
    Panel->SetPadding(FMargin(42.0f, 36.0f));
    if (UOverlaySlot* PanelSlot = Root->AddChildToOverlay(Panel))
    {
        PanelSlot->SetHorizontalAlignment(HAlign_Center);
        PanelSlot->SetVerticalAlignment(VAlign_Center);
    }

    USizeBox* Width = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass());
    Width->SetWidthOverride(390.0f);
    Panel->SetContent(Width);

    UVerticalBox* Column = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
    Width->SetContent(Column);

    UTextBlock* Heading = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
    Heading->SetText(FText::FromString(TEXT("PAUSED")));
    Heading->SetJustification(ETextJustify::Center);
    Heading->SetColorAndOpacity(FSlateColor(FLinearColor::White));
    Heading->SetFont(FSlateFontInfo(FCoreStyle::GetDefaultFont(), 28));
    Column->AddChildToVerticalBox(Heading);

    UTextBlock* Subtitle = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
    Subtitle->SetText(FText::FromString(TEXT("THE WILDERNESS CAN WAIT.")));
    Subtitle->SetJustification(ETextJustify::Center);
    Subtitle->SetColorAndOpacity(FSlateColor(FLinearColor(0.55f, 0.65f, 0.74f)));
    Column->AddChildToVerticalBox(Subtitle);

    MenuItems = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
    Column->AddChildToVerticalBox(MenuItems);

    if (UButton* Continue = AddMenuButton(MenuItems, FText::FromString(TEXT("CONTINUE"))))
        Continue->OnClicked.AddDynamic(this, &UArcticPauseWidget::OnContinueClicked);
    if (UButton* Settings = AddMenuButton(MenuItems, FText::FromString(TEXT("SETTINGS"))))
        Settings->OnClicked.AddDynamic(this, &UArcticPauseWidget::OnSettingsClicked);
    if (UButton* Exit = AddMenuButton(MenuItems, FText::FromString(TEXT("OUT"))))
        Exit->OnClicked.AddDynamic(this, &UArcticPauseWidget::OnExitClicked);
}

void UArcticPauseWidget::BuildSettingsPage()
{
    if (!WidgetTree || !MenuItems)
        return;

    MenuItems->ClearChildren();

    UTextBlock* Info = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
    Info->SetText(FText::FromString(TEXT("SETTINGS\n\nGameplay and graphics controls will appear here when their runtime options are connected. This prototype keeps the current settings unchanged.")));
    Info->SetAutoWrapText(true);
    Info->SetColorAndOpacity(FSlateColor(FLinearColor(0.78f, 0.84f, 0.9f)));
    MenuItems->AddChildToVerticalBox(Info);

    if (UButton* Back = AddMenuButton(MenuItems, FText::FromString(TEXT("BACK"))))
        Back->OnClicked.AddDynamic(this, &UArcticPauseWidget::OnBackClicked);
}

void UArcticPauseWidget::BuildExitConfirmation()
{
    if (!WidgetTree || !MenuItems)
        return;

    MenuItems->ClearChildren();

    UTextBlock* Warning = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
    Warning->SetText(FText::FromString(TEXT("LEAVE THE WILDERNESS?\n\nYour current session will end.")));
    Warning->SetJustification(ETextJustify::Center);
    Warning->SetColorAndOpacity(FSlateColor(FLinearColor(0.88f, 0.91f, 0.95f)));
    MenuItems->AddChildToVerticalBox(Warning);

    if (UButton* Confirm = AddMenuButton(MenuItems, FText::FromString(TEXT("CONFIRM OUT"))))
        Confirm->OnClicked.AddDynamic(this, &UArcticPauseWidget::OnConfirmExitClicked);
    if (UButton* Cancel = AddMenuButton(MenuItems, FText::FromString(TEXT("CANCEL"))))
        Cancel->OnClicked.AddDynamic(this, &UArcticPauseWidget::OnCancelExitClicked);
}

void UArcticPauseWidget::OnContinueClicked()
{
    if (AArcticPlayerCharacter* Player = Cast<AArcticPlayerCharacter>(GetOwningPlayerPawn()))
        Player->ResumeFromPause();
}

void UArcticPauseWidget::OnSettingsClicked()
{
    BuildSettingsPage();
}

void UArcticPauseWidget::OnExitClicked()
{
    BuildExitConfirmation();
}

void UArcticPauseWidget::OnBackClicked()
{
    BuildMainMenu();
}

void UArcticPauseWidget::OnConfirmExitClicked()
{
    if (APlayerController* Controller = GetOwningPlayer())
        UKismetSystemLibrary::QuitGame(this, Controller, EQuitPreference::Quit, false);
}

void UArcticPauseWidget::OnCancelExitClicked()
{
    BuildMainMenu();
}
