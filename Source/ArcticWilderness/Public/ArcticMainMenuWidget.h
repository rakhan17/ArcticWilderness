#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ArcticMainMenuWidget.generated.h"

class UVerticalBox;
class UButton;
class USlider;

/** Native startup menu. The live world remains visible behind this overlay. */
UCLASS()
class ARCTICWILDERNESS_API UArcticMainMenuWidget : public UUserWidget
{
    GENERATED_BODY()

protected:
    virtual void NativeConstruct() override;

private:
    void BuildHomePage();
    void BuildSettingsPage();
    void BuildCreditsPage();
    UButton* AddMenuButton(UVerticalBox* Parent, const FText& Label);

    UFUNCTION()
    void OnExploreClicked();

    UFUNCTION()
    void OnSettingsClicked();

    UFUNCTION()
    void OnCreditsClicked();

    UFUNCTION()
    void OnBackClicked();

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
