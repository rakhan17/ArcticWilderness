#include "ArcticMainMenuWidget.h"

#include "ArcticPlayerCharacter.h"
#include "Components/Border.h"
#include "Components/Button.h"
#include "Components/Overlay.h"
#include "Components/OverlaySlot.h"
#include "Components/SizeBox.h"
#include "Components/Slider.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Blueprint/WidgetTree.h"
#include "GameFramework/GameUserSettings.h"
#include "Kismet/GameplayStatics.h"
#include "Styling/CoreStyle.h"

void UArcticMainMenuWidget::NativeConstruct()
{
    Super::NativeConstruct();
    BuildHomePage();
}

UButton* UArcticMainMenuWidget::AddMenuButton(UVerticalBox* Parent, const FText& Label)
{
    if (!Parent || !WidgetTree)
        return nullptr;

    UButton* Button = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass());
    UTextBlock* Text = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
    Text->SetText(Label);
    Text->SetJustification(ETextJustify::Center);
    Text->SetColorAndOpacity(FSlateColor(FLinearColor(0.93f, 0.96f, 1.0f)));
    Text->SetFont(FSlateFontInfo(FCoreStyle::GetDefaultFont(), 15));
    Button->AddChild(Text);

    if (UVerticalBoxSlot* Slot = Parent->AddChildToVerticalBox(Button))
    {
        Slot->SetPadding(FMargin(0.0f, 7.0f));
        Slot->SetHorizontalAlignment(HAlign_Fill);
    }
    return Button;
}

void UArcticMainMenuWidget::BuildHomePage()
{
    if (!WidgetTree)
        return;

    UOverlay* Root = WidgetTree->ConstructWidget<UOverlay>(UOverlay::StaticClass());
    WidgetTree->RootWidget = Root;

    UBorder* Panel = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass());
    Panel->SetBrushColor(FLinearColor(0.018f, 0.028f, 0.043f, 0.91f));
    Panel->SetPadding(FMargin(48.0f, 42.0f));
    if (UOverlaySlot* Slot = Root->AddChildToOverlay(Panel))
    {
        Slot->SetHorizontalAlignment(HAlign_Center);
        Slot->SetVerticalAlignment(VAlign_Center);
    }

    USizeBox* Width = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass());
    Width->SetWidthOverride(390.0f);
    Panel->SetContent(Width);

    UVerticalBox* Column = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
    Width->SetContent(Column);

    UTextBlock* Eyebrow = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
    Eyebrow->SetText(FText::FromString(TEXT("A WORLD OF QUIET AND COLD")));
    Eyebrow->SetJustification(ETextJustify::Center);
    Eyebrow->SetColorAndOpacity(FSlateColor(FLinearColor(0.53f, 0.72f, 0.83f)));
    Column->AddChildToVerticalBox(Eyebrow);

    UTextBlock* Title = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
    Title->SetText(FText::FromString(TEXT("ARCTIC\nWILDERNESS")));
    Title->SetJustification(ETextJustify::Center);
    Title->SetColorAndOpacity(FSlateColor(FLinearColor::White));
    Title->SetFont(FSlateFontInfo(FCoreStyle::GetDefaultFont(), 34));
    if (UVerticalBoxSlot* TitleSlot = Column->AddChildToVerticalBox(Title))
        TitleSlot->SetPadding(FMargin(0.0f, 12.0f, 0.0f, 24.0f));

    MenuItems = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
    Column->AddChildToVerticalBox(MenuItems);

    if (UButton* Explore = AddMenuButton(MenuItems, FText::FromString(TEXT("EXPLORE"))))
        Explore->OnClicked.AddDynamic(this, &UArcticMainMenuWidget::OnExploreClicked);
    if (UButton* Settings = AddMenuButton(MenuItems, FText::FromString(TEXT("SETTINGS"))))
        Settings->OnClicked.AddDynamic(this, &UArcticMainMenuWidget::OnSettingsClicked);
    if (UButton* Credits = AddMenuButton(MenuItems, FText::FromString(TEXT("CREDITS"))))
        Credits->OnClicked.AddDynamic(this, &UArcticMainMenuWidget::OnCreditsClicked);

    UTextBlock* Footer = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
    Footer->SetText(FText::FromString(TEXT("TAKE YOUR TIME. THE NORTH IS NOT GOING ANYWHERE.")));
    Footer->SetAutoWrapText(true);
    Footer->SetJustification(ETextJustify::Center);
    Footer->SetColorAndOpacity(FSlateColor(FLinearColor(0.42f, 0.53f, 0.64f)));
    if (UVerticalBoxSlot* FooterSlot = Column->AddChildToVerticalBox(Footer))
        FooterSlot->SetPadding(FMargin(0.0f, 22.0f, 0.0f, 0.0f));
}

void UArcticMainMenuWidget::BuildSettingsPage()
{
    if (!WidgetTree || !MenuItems)
        return;
    MenuItems->ClearChildren();

    UTextBlock* Heading = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
    Heading->SetText(FText::FromString(TEXT("SETTINGS")));
    Heading->SetColorAndOpacity(FSlateColor(FLinearColor::White));
    Heading->SetFont(FSlateFontInfo(FCoreStyle::GetDefaultFont(), 22));
    MenuItems->AddChildToVerticalBox(Heading);

    AArcticPlayerCharacter* Player = Cast<AArcticPlayerCharacter>(GetOwningPlayerPawn());
    auto AddSlider = [this](const FString& Label, const float InitialValue) -> USlider*
    {
        UTextBlock* LabelText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
        LabelText->SetText(FText::FromString(Label));
        LabelText->SetColorAndOpacity(FSlateColor(FLinearColor(0.78f, 0.85f, 0.92f)));
        if (UVerticalBoxSlot* LabelSlot = MenuItems->AddChildToVerticalBox(LabelText))
            LabelSlot->SetPadding(FMargin(0.0f, 10.0f, 0.0f, 2.0f));
        USlider* Slider = WidgetTree->ConstructWidget<USlider>(USlider::StaticClass());
        Slider->SetStepSize(0.01f);
        Slider->SetValue(InitialValue);
        MenuItems->AddChildToVerticalBox(Slider);
        return Slider;
    };

    const float Sensitivity = Player
        ? FMath::GetMappedRangeValueClamped(FVector2D(0.2f, 2.5f), FVector2D(0.0f, 1.0f), Player->GetMouseSensitivity())
        : 0.35f;
    SensitivitySlider = AddSlider(TEXT("MOUSE SENSITIVITY"), Sensitivity);
    SensitivitySlider->OnValueChanged.AddDynamic(this, &UArcticMainMenuWidget::OnSensitivityChanged);

    const float FOV = Player
        ? FMath::GetMappedRangeValueClamped(FVector2D(70.0f, 110.0f), FVector2D(0.0f, 1.0f), Player->GetCameraFieldOfView())
        : 0.5f;
    FOVSlider = AddSlider(TEXT("FIELD OF VIEW"), FOV);
    FOVSlider->OnValueChanged.AddDynamic(this, &UArcticMainMenuWidget::OnFOVChanged);

    UGameUserSettings* UserSettings = UGameUserSettings::GetGameUserSettings();
    const int32 Quality = UserSettings ? UserSettings->GetOverallScalabilityLevel() : 2;
    GraphicsQualitySlider = AddSlider(TEXT("GRAPHICS QUALITY"), FMath::Clamp(Quality / 3.0f, 0.0f, 1.0f));
    GraphicsQualitySlider->OnValueChanged.AddDynamic(this, &UArcticMainMenuWidget::OnGraphicsQualityChanged);

    if (UButton* Back = AddMenuButton(MenuItems, FText::FromString(TEXT("BACK"))))
        Back->OnClicked.AddDynamic(this, &UArcticMainMenuWidget::OnBackClicked);
}

void UArcticMainMenuWidget::BuildCreditsPage()
{
    if (!WidgetTree || !MenuItems)
        return;
    MenuItems->ClearChildren();

    UTextBlock* Heading = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
    Heading->SetText(FText::FromString(TEXT("CREDITS")));
    Heading->SetColorAndOpacity(FSlateColor(FLinearColor::White));
    Heading->SetFont(FSlateFontInfo(FCoreStyle::GetDefaultFont(), 22));
    MenuItems->AddChildToVerticalBox(Heading);

    UTextBlock* Credits = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
    Credits->SetText(FText::FromString(TEXT("ARCTIC WILDERNESS\n\nAn independent wilderness simulation project.\n\nCreated with Unreal Engine.\nBuilt around the quiet beauty of the far north.")));
    Credits->SetAutoWrapText(true);
    Credits->SetJustification(ETextJustify::Center);
    Credits->SetColorAndOpacity(FSlateColor(FLinearColor(0.76f, 0.84f, 0.91f)));
    if (UVerticalBoxSlot* Slot = MenuItems->AddChildToVerticalBox(Credits))
        Slot->SetPadding(FMargin(0.0f, 18.0f));
    if (UButton* Back = AddMenuButton(MenuItems, FText::FromString(TEXT("BACK"))))
        Back->OnClicked.AddDynamic(this, &UArcticMainMenuWidget::OnBackClicked);
}

void UArcticMainMenuWidget::OnExploreClicked()
{
    if (AArcticPlayerCharacter* Player = Cast<AArcticPlayerCharacter>(GetOwningPlayerPawn()))
        Player->StartExploration();
}

void UArcticMainMenuWidget::OnSettingsClicked()
{
    BuildSettingsPage();
}

void UArcticMainMenuWidget::OnCreditsClicked()
{
    BuildCreditsPage();
}

void UArcticMainMenuWidget::OnBackClicked()
{
    BuildHomePage();
}

void UArcticMainMenuWidget::OnSensitivityChanged(const float Value)
{
    if (AArcticPlayerCharacter* Player = Cast<AArcticPlayerCharacter>(GetOwningPlayerPawn()))
        Player->SetMouseSensitivity(FMath::GetMappedRangeValueClamped(
            FVector2D(0.0f, 1.0f), FVector2D(0.2f, 2.5f), Value));
}

void UArcticMainMenuWidget::OnFOVChanged(const float Value)
{
    if (AArcticPlayerCharacter* Player = Cast<AArcticPlayerCharacter>(GetOwningPlayerPawn()))
        Player->SetCameraFieldOfView(FMath::GetMappedRangeValueClamped(
            FVector2D(0.0f, 1.0f), FVector2D(70.0f, 110.0f), Value));
}

void UArcticMainMenuWidget::OnGraphicsQualityChanged(const float Value)
{
    if (UGameUserSettings* UserSettings = UGameUserSettings::GetGameUserSettings())
    {
        UserSettings->SetOverallScalabilityLevel(FMath::Clamp(FMath::RoundToInt(Value * 3.0f), 0, 3));
        UserSettings->ApplySettings(false);
    }
}
