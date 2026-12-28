#include "ArcticPlayerCharacter.h"
#include "ArcticFootprint.h"

#include "Camera/CameraComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Engine/World.h"
#include "Engine/EngineTypes.h"

AArcticPlayerCharacter::AArcticPlayerCharacter()
{
    PrimaryActorTick.bCanEverTick = true;

    bUseControllerRotationPitch = true;
    bUseControllerRotationYaw = true;
    bUseControllerRotationRoll = false;

    GetCharacterMovement()->bOrientRotationToMovement = false;
    GetCharacterMovement()->MaxWalkSpeed = 360.0f;
    GetCharacterMovement()->BrakingDecelerationWalking = 1400.0f;
    GetCharacterMovement()->AirControl = 0.25f;

    FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
    FirstPersonCamera->SetupAttachment(GetCapsuleComponent());
    FirstPersonCamera->SetRelativeLocation(FVector(0.0f, 0.0f, 64.0f));
    FirstPersonCamera->bUsePawnControlRotation = true;
}

void AArcticPlayerCharacter::Tick(const float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    const FVector Velocity = GetVelocity();
    const FVector HorizontalVelocity(Velocity.X, Velocity.Y, 0.0f);
    if (GetCharacterMovement()->IsMovingOnGround() && HorizontalVelocity.Size() > 85.0f)
    {
        FootstepAccumulator += DeltaSeconds;
        if (FootstepAccumulator >= 0.38f)
        {
            FootstepAccumulator = 0.0f;
            const FVector Side = GetActorRightVector() * (bNextFootLeft ? -11.0f : 11.0f);
            const FVector TraceStart = GetActorLocation() - FVector(0.0f, 0.0f, 35.0f) + Side;
            const FVector TraceEnd = TraceStart - FVector(0.0f, 0.0f, 260.0f);
            FHitResult GroundHit;
            FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(ArcticFootprintTrace), false, this);

            if (GetWorld()->LineTraceSingleByChannel(
                GroundHit, TraceStart, TraceEnd, ECC_Visibility, QueryParams))
            {
                const FRotator FootprintRotation(0.0f, HorizontalVelocity.Rotation().Yaw, 0.0f);
                const FVector FootprintLocation = GroundHit.ImpactPoint + FVector(0.0f, 0.0f, 1.2f);
                GetWorld()->SpawnActor<AArcticFootprint>(
                    AArcticFootprint::StaticClass(), FootprintLocation, FootprintRotation);
            }

            bNextFootLeft = !bNextFootLeft;
        }
    }
    else
    {
        FootstepAccumulator = 0.0f;
    }
}

void AArcticPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    check(PlayerInputComponent);

    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &AArcticPlayerCharacter::MoveForward);
    PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &AArcticPlayerCharacter::MoveRight);
    PlayerInputComponent->BindAxis(TEXT("Turn"), this, &AArcticPlayerCharacter::Turn);
    PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &AArcticPlayerCharacter::LookUp);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Pressed, this, &ACharacter::Jump);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Released, this, &ACharacter::StopJumping);
}

void AArcticPlayerCharacter::MoveForward(const float Value)
{
    if (Controller && !FMath::IsNearlyZero(Value))
    {
        AddMovementInput(GetActorForwardVector(), Value);
    }
}

void AArcticPlayerCharacter::MoveRight(const float Value)
{
    if (Controller && !FMath::IsNearlyZero(Value))
    {
        AddMovementInput(GetActorRightVector(), Value);
    }
}

void AArcticPlayerCharacter::Turn(const float Value)
{
    AddControllerYawInput(Value);
}

void AArcticPlayerCharacter::LookUp(const float Value)
{
    AddControllerPitchInput(Value);
}
