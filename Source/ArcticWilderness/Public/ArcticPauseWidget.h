#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ArcticPauseWidget.generated.h"

class UVerticalBox;
class UButton;
class USlider;

/** Lightweight native pause overlay; no authored UMG asset is required. */
UCLASS()
class ARCTICWILDERNESS_API UArcticPauseWidget : public UUserWidget
{
    GENERATED_BODY()

protected:
    virtual void NativeConstruct() override;

private:
    void BuildMainMenu();
    void BuildSettingsPage();
    void BuildExitConfirmation();
    UButton* AddMenuButton(UVerticalBox* Parent, const FText& Label);

    UFUNCTION()
    void OnContinueClicked();

    UFUNCTION()
    void OnSettingsClicked();

    UFUNCTION()
    void OnExitClicked();

    UFUNCTION()
    void OnBackClicked();

    UFUNCTION()
    void OnConfirmExitClicked();

    UFUNCTION()
    void OnCancelExitClicked();

    UFUNCTION()
    void OnSensitivityChanged(float Value);

    UFUNCTION()
    void OnFOVChanged(float Value);

    UFUNCTION()
    void OnGraphicsQualityChanged(float Value);

    UPROPERTY()
    TObjectPtr<UVerticalBox> MenuItems;

    UPROPERTY()
    TObjectPtr<USlider> SensitivitySlider;

    UPROPERTY()
    TObjectPtr<USlider> FOVSlider;

    UPROPERTY()
    TObjectPtr<USlider> GraphicsQualitySlider;
};
