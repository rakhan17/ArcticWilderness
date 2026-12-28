#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "ArcticPlayerCharacter.generated.h"

class AArcticAudioEnvironment;

class UCameraComponent;
class UArcticPauseWidget;
class UArcticMainMenuWidget;
class USpringArmComponent;
class UInputComponent;
class UProceduralMeshComponent;

struct FArcticBreathPuff
{
    FVector Location = FVector::ZeroVector;
    FVector Velocity = FVector::ZeroVector;
    float Age = 0.0f;
    float Lifetime = 1.8f;
    float Size = 8.0f;
};

/**
 * Minimal first-person pawn foundation with keyboard and mouse fallback input.
 * Enhanced Input assets can replace these bindings as the settings UI is built.
 */
UCLASS(config=Game)
class ARCTICWILDERNESS_API AArcticPlayerCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AArcticPlayerCharacter();

    UCameraComponent* GetFirstPersonCamera() const { return FirstPersonCamera; }
    void ResumeFromPause();
    void StartExploration();
    float GetMouseSensitivity() const { return MouseSensitivity; }
    float GetCameraFieldOfView() const { return CameraFieldOfView; }
    void SetMouseSensitivity(float Value);
    void SetCameraFieldOfView(float Value);

protected:
    virtual void BeginPlay() override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    virtual void Tick(float DeltaSeconds) override;

    void MoveForward(float Value);
    void MoveRight(float Value);
    void Turn(float Value);
    void LookUp(float Value);
    void TogglePause();
    void UpdatePauseCamera(float DeltaSeconds);
    void UpdateMenuCamera(float DeltaSeconds);

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
    TObjectPtr<UCameraComponent> FirstPersonCamera;

    UPROPERTY(Transient)
    TObjectPtr<UArcticPauseWidget> PauseWidget;

    UPROPERTY(Transient)
    TObjectPtr<UArcticMainMenuWidget> MainMenuWidget;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Arctic|Breath")
    TObjectPtr<UProceduralMeshComponent> BreathMesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Arctic|Goggles")
    TObjectPtr<UProceduralMeshComponent> GogglesMesh;

private:
    void UpdateWindResponse(float DeltaSeconds);
    void UpdateBreath(float DeltaSeconds);
    void RebuildBreathMesh(float ColdFactor);
    void UpdateGoggles(float DeltaSeconds);
    void RebuildGogglesMesh(float FrostAmount, float SnowAmount, float CondensationAmount);

    UPROPERTY(EditDefaultsOnly, Category = "Arctic|Wind", meta = (ClampMin = "0.0", ClampMax = "3.0"))
    float WindCameraSwayDegrees = 1.35f;

    UPROPERTY(EditDefaultsOnly, Category = "Arctic|Wind", meta = (ClampMin = "0.0", ClampMax = "10.0"))
    float WindCameraDriftCentimeters = 1.8f;

    UPROPERTY(Config, EditAnywhere, Category = "Settings|Controls", meta = (ClampMin = "0.2", ClampMax = "2.5"))
    float MouseSensitivity = 1.0f;

    UPROPERTY(Config, EditAnywhere, Category = "Settings|Graphics", meta = (ClampMin = "70.0", ClampMax = "110.0"))
    float CameraFieldOfView = 90.0f;

    FVector CameraBaseLocation = FVector::ZeroVector;
    float PauseCameraArmLength = 0.0f;
    bool bPauseTransitionActive = false;
    bool bPauseRequested = false;
    bool bMenuCameraTransitionActive = false;
    bool bMenuCameraReturningToPlayer = false;
    FRotator WindSwayRotation = FRotator::ZeroRotator;
    FVector WindSwayLocation = FVector::ZeroVector;
    float WindGustPhase = 0.0f;
    float BreathAccumulator = 0.0f;
    float GogglesUpdateAccumulator = 0.0f;
    float GoggleFrostAmount = 0.0f;
    float GoggleSnowAmount = 0.0f;
    float GoggleCondensationAmount = 0.0f;
    bool bGogglesMeshCreated = false;
    bool bBreathMeshCreated = false;
    TArray<FArcticBreathPuff> BreathPuffs;
    float FootstepAccumulator = 0.0f;
    float SnowTrailAccumulator = 0.0f;
    bool bNextFootLeft = true;
    TWeakObjectPtr<AArcticAudioEnvironment> AudioEnvironment;
};
