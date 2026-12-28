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
    void UpdateWindResponse(float DeltaSeconds);

    UPROPERTY(EditDefaultsOnly, Category = "Arctic|Wind", meta = (ClampMin = "0.0", ClampMax = "3.0"))
    float WindCameraSwayDegrees = 1.35f;

    UPROPERTY(EditDefaultsOnly, Category = "Arctic|Wind", meta = (ClampMin = "0.0", ClampMax = "10.0"))
    float WindCameraDriftCentimeters = 1.8f;

    FVector CameraBaseLocation = FVector::ZeroVector;
    FRotator WindSwayRotation = FRotator::ZeroRotator;
    FVector WindSwayLocation = FVector::ZeroVector;
    float WindGustPhase = 0.0f;
    float FootstepAccumulator = 0.0f;
    bool bNextFootLeft = true;
};
