#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "ArcticPlayerCharacter.generated.h"

class UCameraComponent;
class UInputComponent;

/**
 * Minimal first-person pawn foundation with keyboard and mouse fallback input.
 * Enhanced Input assets can replace these bindings as the settings UI is built.
 */
UCLASS()
class ARCTICWILDERNESS_API AArcticPlayerCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AArcticPlayerCharacter();

    UCameraComponent* GetFirstPersonCamera() const { return FirstPersonCamera; }

protected:
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    virtual void Tick(float DeltaSeconds) override;

    void MoveForward(float Value);
    void MoveRight(float Value);
    void Turn(float Value);
    void LookUp(float Value);

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
    TObjectPtr<UCameraComponent> FirstPersonCamera;

private:
    float FootstepAccumulator = 0.0f;
    bool bNextFootLeft = true;
};
