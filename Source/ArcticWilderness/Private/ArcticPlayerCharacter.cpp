#include "ArcticPlayerCharacter.h"
#include "ArcticFootprint.h"
#include "ArcticSnowTrail.h"
#include "ArcticWeatherSubsystem.h"
#include "ArcticAudioEnvironment.h"
#include "ArcticPauseWidget.h"
#include "ArcticMainMenuWidget.h"

#include "Camera/CameraComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Components/ProceduralMeshComponent.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"
#include "Components/InputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerInput.h"
#include "Blueprint/UserWidget.h"
#include "Engine/World.h"
#include "Engine/EngineTypes.h"

AArcticPlayerCharacter::AArcticPlayerCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.bTickEvenWhenPaused = true;

    bUseControllerRotationPitch = true;
    bUseControllerRotationYaw = true;
    bUseControllerRotationRoll = false;
    GetMesh()->SetOwnerNoSee(true);

    GetCharacterMovement()->bOrientRotationToMovement = false;
    GetCharacterMovement()->MaxWalkSpeed = 360.0f;
    GetCharacterMovement()->BrakingDecelerationWalking = 1400.0f;
    GetCharacterMovement()->AirControl = 0.25f;

    // Keep player look rotation on the boom and apply environmental sway locally
    // to the camera. This prevents wind response from fighting controller rotation.
    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(GetCapsuleComponent());
    CameraBoom->TargetArmLength = 0.0f;
    CameraBoom->SocketOffset = FVector(0.0f, 0.0f, 64.0f);
    CameraBoom->bUsePawnControlRotation = true;
    CameraBoom->bDoCollisionTest = false;

    FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
    FirstPersonCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FirstPersonCamera->SetRelativeLocation(FVector::ZeroVector);
    FirstPersonCamera->SetRelativeRotation(FRotator::ZeroRotator);
    FirstPersonCamera->bUsePawnControlRotation = false;
    CameraBaseLocation = FirstPersonCamera->GetRelativeLocation();

    BreathMesh = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("BreathMesh"));
    BreathMesh->SetupAttachment(FirstPersonCamera);
    BreathMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    BreathMesh->SetGenerateOverlapEvents(false);
    BreathMesh->SetCastShadow(false);
    BreathMesh->SetReceivesDecals(false);

    GogglesMesh = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("GogglesOverlayMesh"));
    GogglesMesh->SetupAttachment(FirstPersonCamera);
    GogglesMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    GogglesMesh->SetGenerateOverlapEvents(false);
    GogglesMesh->SetCastShadow(false);
    GogglesMesh->SetReceivesDecals(false);

    static ConstructorHelpers::FObjectFinder<UMaterialInterface> BreathMaterial(
        TEXT("/Engine/EngineMaterials/DefaultParticle.DefaultParticle"));
    if (BreathMaterial.Succeeded())
    {
        BreathMesh->SetMaterial(0, BreathMaterial.Object);
        GogglesMesh->SetMaterial(0, BreathMaterial.Object);
    }
}

void AArcticPlayerCharacter::BeginPlay()
{
    Super::BeginPlay();
    if (FirstPersonCamera)
    {
        FirstPersonCamera->SetFieldOfView(CameraFieldOfView);
    }
    if (GetWorld())
    {
        AudioEnvironment = Cast<AArcticAudioEnvironment>(
            UGameplayStatics::GetActorOfClass(GetWorld(), AArcticAudioEnvironment::StaticClass()));
    }

}

void AArcticPlayerCharacter::Tick(const float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    UpdatePauseCamera(DeltaSeconds);
    UpdateMenuCamera(DeltaSeconds);
    if (bPauseRequested || bPauseTransitionActive)
    {
        return;
    }
    UpdateWindResponse(DeltaSeconds);
    UpdateBreath(DeltaSeconds);
    UpdateGoggles(DeltaSeconds);

    const FVector Velocity = GetVelocity();
    const FVector HorizontalVelocity(Velocity.X, Velocity.Y, 0.0f);
    const float HorizontalSpeed = HorizontalVelocity.Size();
    const bool bGrounded = GetCharacterMovement()->IsMovingOnGround();

    if (bGrounded && HorizontalSpeed > 85.0f)
    {
        if (HorizontalSpeed > 260.0f)
        {
            // Fast movement leaves a broader compressed trough with powder berms.
            SnowTrailAccumulator += DeltaSeconds;
            FootstepAccumulator = 0.0f;
            if (SnowTrailAccumulator >= 0.58f)
            {
                SnowTrailAccumulator = 0.0f;
                const FVector TraceStart = GetActorLocation() - FVector(0.0f, 0.0f, 35.0f);
                const FVector TraceEnd = TraceStart - FVector(0.0f, 0.0f, 260.0f);
                FHitResult GroundHit;
                FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(ArcticSnowTrailTrace), false, this);

                if (GetWorld()->LineTraceSingleByChannel(
                    GroundHit, TraceStart, TraceEnd, ECC_Visibility, QueryParams))
                {
                    const FRotator TrailRotation(0.0f, HorizontalVelocity.Rotation().Yaw - 90.0f, 0.0f);
                    const FVector TrailLocation = GroundHit.ImpactPoint
                        - HorizontalVelocity.GetSafeNormal2D() * 72.0f
                        + FVector(0.0f, 0.0f, 1.0f);
                    GetWorld()->SpawnActor<AArcticSnowTrail>(
                        AArcticSnowTrail::StaticClass(), TrailLocation, TrailRotation);
                    if (AudioEnvironment.IsValid())
                    {
                        AudioEnvironment->PlaySnowTrail(GroundHit.ImpactPoint, HorizontalSpeed);
                    }
                }
            }
        }
        else
        {
            SnowTrailAccumulator = 0.0f;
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
                    const FRotator FootprintRotation(0.0f, HorizontalVelocity.Rotation().Yaw - 90.0f, 0.0f);
                    const FVector FootprintLocation = GroundHit.ImpactPoint + FVector(0.0f, 0.0f, 1.2f);
                    GetWorld()->SpawnActor<AArcticFootprint>(
                        AArcticFootprint::StaticClass(), FootprintLocation, FootprintRotation);
                    if (AudioEnvironment.IsValid())
                    {
                        AudioEnvironment->PlaySnowFootstep(GroundHit.ImpactPoint, HorizontalSpeed);
                    }
                }

                bNextFootLeft = !bNextFootLeft;
            }
        }
    }
    else
    {
        FootstepAccumulator = 0.0f;
        SnowTrailAccumulator = 0.0f;
    }
}

void AArcticPlayerCharacter::UpdateWindResponse(const float DeltaSeconds)
{
    if (!FirstPersonCamera || !GetWorld())
    {
        return;
    }

    const UArcticWeatherSubsystem* Weather = GetWorld()->GetSubsystem<UArcticWeatherSubsystem>();
    if (!Weather)
    {
        return;
    }

    const FArcticWeatherSample LocalWeather = Weather->GetWeatherAtLocation(FirstPersonCamera->GetComponentLocation());
    const float WindSpeed = LocalWeather.WindSpeed;
    const float GustIntensity = LocalWeather.GustIntensity;
    const FVector WorldWind = LocalWeather.WindDirection.GetSafeNormal2D();
    const FVector LocalWind = GetActorTransform().InverseTransformVectorNoScale(WorldWind).GetSafeNormal2D();

    // Wind response is intentionally subtle: shelter reduces it through the shared
    // weather subsystem, while gust pulses add a brief, smoothly blended camera lean.
    const float Exposure = FMath::Clamp(WindSpeed / 900.0f, 0.0f, 1.0f);
    const float Time = GetWorld()->GetTimeSeconds();
    const float GustWave = 0.5f + 0.5f * FMath::Sin(Time * 1.35f + WindGustPhase);
    const float Gust = FMath::Clamp(GustIntensity, 0.0f, 1.0f) * GustWave;
    const float Strength = Exposure * (0.72f + Gust * 0.55f);

    const float TargetRoll = -LocalWind.Y * WindCameraSwayDegrees * Strength;
    const float TargetPitch = LocalWind.X * WindCameraSwayDegrees * 0.42f * Strength;
    const FRotator TargetRotation(TargetPitch, 0.0f, TargetRoll);
    WindSwayRotation = FMath::RInterpTo(WindSwayRotation, TargetRotation, DeltaSeconds, 2.4f);

    const FVector TargetLocation(
        -LocalWind.X * WindCameraDriftCentimeters * Strength,
        -LocalWind.Y * WindCameraDriftCentimeters * Strength,
        FMath::Sin(Time * 1.8f) * 0.18f * Strength);
    WindSwayLocation = FMath::VInterpTo(WindSwayLocation, TargetLocation, DeltaSeconds, 2.0f);

    FirstPersonCamera->SetRelativeRotation(WindSwayRotation);
    FirstPersonCamera->SetRelativeLocation(CameraBaseLocation + WindSwayLocation);
}


void AArcticPlayerCharacter::UpdateBreath(const float DeltaSeconds)
{
    if (!FirstPersonCamera || !BreathMesh || !GetWorld())
    {
        return;
    }

    const UArcticWeatherSubsystem* Weather = GetWorld()->GetSubsystem<UArcticWeatherSubsystem>();
    if (!Weather)
    {
        return;
    }

    // Cold air makes exhaled moisture visible. Warm conditions smoothly suppress it.
    const FArcticWeatherSample LocalWeather = Weather->GetWeatherAtLocation(FirstPersonCamera->GetComponentLocation());
    const float TemperatureC = LocalWeather.AirTemperatureC;
    const float ColdFactor = FMath::Clamp((5.0f - TemperatureC) / 30.0f, 0.0f, 1.0f);

    if (ColdFactor > 0.05f)
    {
        BreathAccumulator += DeltaSeconds;
        const float MovementFactor = GetVelocity().Size2D() > 100.0f ? 1.18f : 1.0f;
        const float BreathInterval = FMath::Lerp(3.15f, 2.65f, ColdFactor) / MovementFactor;

        if (BreathAccumulator >= BreathInterval)
        {
            BreathAccumulator = 0.0f;

            FArcticBreathPuff Puff;
            Puff.Location = FVector(34.0f, FMath::FRandRange(-1.8f, 1.8f), -11.0f);
            Puff.Velocity = FVector(48.0f, 0.0f, 16.0f);
            Puff.Lifetime = FMath::FRandRange(1.45f, 2.05f);
            Puff.Size = FMath::Lerp(6.5f, 10.0f, ColdFactor);
            BreathPuffs.Add(Puff);
        }
    }
    else
    {
        BreathAccumulator = 0.0f;
    }

    const FVector WorldWind = LocalWeather.WindDirection.GetSafeNormal2D();
    const FVector CameraWind = FirstPersonCamera->GetComponentTransform()
        .InverseTransformVectorNoScale(WorldWind).GetSafeNormal();
    const float WindDrift = FMath::Clamp(LocalWeather.WindSpeed / 700.0f, 0.0f, 1.0f);

    for (FArcticBreathPuff& Puff : BreathPuffs)
    {
        Puff.Age += DeltaSeconds;
        Puff.Velocity += (CameraWind * (18.0f + WindDrift * 72.0f) + FVector(0.0f, 0.0f, 8.0f)) * DeltaSeconds;
        Puff.Velocity *= FMath::Exp(-0.38f * DeltaSeconds);
        Puff.Location += Puff.Velocity * DeltaSeconds;
    }

    for (int32 Index = BreathPuffs.Num() - 1; Index >= 0; --Index)
    {
        if (BreathPuffs[Index].Age >= BreathPuffs[Index].Lifetime)
        {
            BreathPuffs.RemoveAtSwap(Index, 1, EAllowShrinking::No);
        }
    }

    RebuildBreathMesh(ColdFactor);
}

void AArcticPlayerCharacter::RebuildBreathMesh(const float ColdFactor)
{
    if (!BreathMesh)
    {
        return;
    }

    if (BreathPuffs.IsEmpty() || ColdFactor <= 0.05f)
    {
        if (bBreathMeshCreated)
        {
            BreathMesh->ClearMeshSection(0);
            bBreathMeshCreated = false;
        }
        return;
    }

    TArray<FVector> Vertices;
    TArray<int32> Triangles;
    TArray<FVector> Normals;
    TArray<FVector2D> UVs;
    TArray<FLinearColor> Colors;
    TArray<FProcMeshTangent> Tangents;

    Vertices.Reserve(BreathPuffs.Num() * 12);
    Triangles.Reserve(BreathPuffs.Num() * 18);
    Normals.Reserve(BreathPuffs.Num() * 12);
    UVs.Reserve(BreathPuffs.Num() * 12);
    Colors.Reserve(BreathPuffs.Num() * 12);

    for (const FArcticBreathPuff& Puff : BreathPuffs)
    {
        const float LifeAlpha = FMath::Clamp(1.0f - Puff.Age / Puff.Lifetime, 0.0f, 1.0f);
        const float FadeIn = FMath::Clamp(Puff.Age / 0.16f, 0.0f, 1.0f);
        const float Opacity = LifeAlpha * FadeIn * ColdFactor * 0.34f;
        const float Expansion = 1.0f + (Puff.Age / Puff.Lifetime) * 1.25f;
        const FVector Center = Puff.Location;

        // Three overlapping camera-facing quads create a soft, layered breath puff.
        for (int32 Layer = 0; Layer < 3; ++Layer)
        {
            const float LayerScale = Expansion * (1.0f + Layer * 0.24f);
            const FVector LayerCenter = Center + FVector(0.0f, (Layer - 1) * 2.2f, Layer * 1.7f);
            const float HalfWidth = Puff.Size * LayerScale;
            const float HalfHeight = Puff.Size * 0.62f * LayerScale;
            const int32 Base = Vertices.Num();

            Vertices.Add(LayerCenter + FVector(0.0f, -HalfWidth, -HalfHeight));
            Vertices.Add(LayerCenter + FVector(0.0f, HalfWidth, -HalfHeight));
            Vertices.Add(LayerCenter + FVector(0.0f, HalfWidth, HalfHeight));
            Vertices.Add(LayerCenter + FVector(0.0f, -HalfWidth, HalfHeight));

            Triangles.Append({Base, Base + 2, Base + 1, Base, Base + 3, Base + 2});
            for (int32 VertexIndex = 0; VertexIndex < 4; ++VertexIndex)
            {
                Normals.Add(FVector(-1.0f, 0.0f, 0.0f));
                UVs.Add(FVector2D(VertexIndex == 1 || VertexIndex == 2 ? 1.0f : 0.0f,
                    VertexIndex >= 2 ? 1.0f : 0.0f));
                Colors.Add(FLinearColor(0.78f, 0.88f, 1.0f, Opacity / (1.0f + Layer * 0.65f)));
            }
        }
    }

    if (bBreathMeshCreated)
    {
        BreathMesh->UpdateMeshSection_LinearColor(0, Vertices, Normals, UVs, Colors, Tangents);
    }
    else
    {
        BreathMesh->CreateMeshSection_LinearColor(0, Vertices, Triangles, Normals, UVs, Colors, Tangents, false);
        bBreathMeshCreated = true;
    }
}


void AArcticPlayerCharacter::UpdateGoggles(const float DeltaSeconds)
{
    if (!GogglesMesh || !GetWorld())
    {
        return;
    }

    const UArcticWeatherSubsystem* Weather = GetWorld()->GetSubsystem<UArcticWeatherSubsystem>();
    if (!Weather)
    {
        return;
    }

    const FArcticWeatherSample LocalWeather = Weather->GetWeatherAtLocation(
        FirstPersonCamera ? FirstPersonCamera->GetComponentLocation() : GetActorLocation());
    const float TemperatureC = LocalWeather.AirTemperatureC;
    const float ColdFactor = FMath::Clamp((4.0f - TemperatureC) / 28.0f, 0.0f, 1.0f);
    const float WindSpeed = LocalWeather.WindSpeed;
    const float WindFactor = FMath::Clamp(WindSpeed / 850.0f, 0.0f, 1.0f);
    const float MovementFactor = FMath::Clamp(GetVelocity().Size2D() / 360.0f, 0.0f, 1.0f);

    // Frost builds slowly in cold air; stronger exposed wind clears loose surface snow.
    const float FrostTarget = ColdFactor * 0.72f;
    GoggleFrostAmount = FMath::FInterpTo(GoggleFrostAmount, FrostTarget, DeltaSeconds, 0.12f);
    const float SnowBuildRate = (1.0f - WindFactor) * (0.018f + ColdFactor * 0.035f);
    const float SnowClearRate = WindFactor * 0.16f;
    GoggleSnowAmount = FMath::Clamp(
        GoggleSnowAmount + (SnowBuildRate - SnowClearRate) * DeltaSeconds, 0.0f, 0.82f);

    // Warm breath and exertion briefly fog the inner lens; cold and airflow dissipate it.
    const float CondensationTarget = FMath::Clamp(
        (0.12f + MovementFactor * 0.46f) * (1.0f - ColdFactor * 0.48f), 0.0f, 0.55f);
    const float CondensationSpeed = WindFactor > 0.35f ? 1.5f : 0.38f;
    GoggleCondensationAmount = FMath::FInterpTo(
        GoggleCondensationAmount, CondensationTarget, DeltaSeconds, CondensationSpeed);

    GogglesUpdateAccumulator += DeltaSeconds;
    if (GogglesUpdateAccumulator >= 0.12f)
    {
        GogglesUpdateAccumulator = 0.0f;
        RebuildGogglesMesh(GoggleFrostAmount, GoggleSnowAmount, GoggleCondensationAmount);
    }
}

void AArcticPlayerCharacter::RebuildGogglesMesh(
    const float FrostAmount, const float SnowAmount, const float CondensationAmount)
{
    if (!GogglesMesh)
    {
        return;
    }

    TArray<FVector> Vertices;
    TArray<int32> Triangles;
    TArray<FVector> Normals;
    TArray<FVector2D> UVs;
    TArray<FLinearColor> Colors;
    TArray<FProcMeshTangent> Tangents;

    auto AddQuad = [&](const FVector& A, const FVector& B, const FVector& C, const FVector& D,
                       const FLinearColor& Color)
    {
        const int32 Base = Vertices.Num();
        Vertices.Append({A, B, C, D});
        Triangles.Append({Base, Base + 2, Base + 1, Base, Base + 3, Base + 2});
        for (int32 Index = 0; Index < 4; ++Index)
        {
            Normals.Add(FVector(-1.0f, 0.0f, 0.0f));
            UVs.Add(FVector2D(Index == 1 || Index == 2 ? 1.0f : 0.0f, Index >= 2 ? 1.0f : 0.0f));
            Colors.Add(Color);
        }
    };

    // Approximate inner lens boundary in camera-local coordinates; central view stays open.
    constexpr float LensDepth = 36.0f;
    constexpr float HalfWidth = 22.0f;
    constexpr float HalfHeight = 12.4f;
    constexpr float Frame = 1.15f;
    const FLinearColor FrameColor(0.018f, 0.026f, 0.034f, 0.92f);
    AddQuad(FVector(LensDepth, -HalfWidth, HalfHeight - Frame),
            FVector(LensDepth, HalfWidth, HalfHeight - Frame),
            FVector(LensDepth, HalfWidth, HalfHeight),
            FVector(LensDepth, -HalfWidth, HalfHeight), FrameColor);
    AddQuad(FVector(LensDepth, -HalfWidth, -HalfHeight),
            FVector(LensDepth, HalfWidth, -HalfHeight),
            FVector(LensDepth, HalfWidth, -HalfHeight + Frame),
            FVector(LensDepth, -HalfWidth, -HalfHeight + Frame), FrameColor);
    AddQuad(FVector(LensDepth, -HalfWidth, -HalfHeight + Frame),
            FVector(LensDepth, -HalfWidth + Frame, -HalfHeight + Frame),
            FVector(LensDepth, -HalfWidth + Frame, HalfHeight - Frame),
            FVector(LensDepth, -HalfWidth, HalfHeight - Frame), FrameColor);
    AddQuad(FVector(LensDepth, HalfWidth - Frame, -HalfHeight + Frame),
            FVector(LensDepth, HalfWidth, -HalfHeight + Frame),
            FVector(LensDepth, HalfWidth, HalfHeight - Frame),
            FVector(LensDepth, HalfWidth - Frame, HalfHeight - Frame), FrameColor);

    // Frost crystals form irregular pale strips along the inside of the lens rim.
    const float FrostAlpha = FrostAmount * 0.38f;
    for (int32 Segment = 0; Segment < 14; ++Segment)
    {
        const float Y = -HalfWidth + 2.0f + Segment * 3.05f;
        const float Seed = static_cast<float>(Segment);
        const float Width = 0.65f + (0.5f + 0.5f * FMath::Sin(Seed * 4.17f)) * 0.9f;
        const float Height = (0.45f + (0.5f + 0.5f * FMath::Sin(Seed * 2.31f)) * 0.9f) * FrostAmount;
        const float Z = HalfHeight - Frame - (0.1f + (0.5f + 0.5f * FMath::Sin(Seed * 3.73f)) * 0.45f);
        AddQuad(FVector(LensDepth - 0.15f, Y, Z - Height),
                FVector(LensDepth - 0.15f, Y + Width, Z - Height * 0.55f),
                FVector(LensDepth - 0.15f, Y + Width * 0.72f, Z + Height),
                FVector(LensDepth - 0.15f, Y + Width * 0.18f, Z + Height * 0.7f),
                FLinearColor(0.72f, 0.88f, 1.0f, FrostAlpha));
    }

    // Loose snow gathers at the upper rim and is gradually blown away by strong wind.
    if (SnowAmount > 0.01f)
    {
        AddQuad(FVector(LensDepth - 0.25f, -HalfWidth + 1.0f, HalfHeight - Frame - SnowAmount * 1.8f),
                FVector(LensDepth - 0.25f, HalfWidth - 1.0f, HalfHeight - Frame - SnowAmount * 1.8f),
                FVector(LensDepth - 0.25f, HalfWidth - 1.0f, HalfHeight - Frame + 0.15f),
                FVector(LensDepth - 0.25f, -HalfWidth + 1.0f, HalfHeight - Frame + 0.15f),
                FLinearColor(0.78f, 0.88f, 0.96f, SnowAmount * 0.62f));
    }

    // Condensation is kept near the lower corners so it never obscures the main view.
    for (int32 Side = 0; Side < 2; ++Side)
    {
        const float Y = Side == 0 ? -HalfWidth + 4.0f : HalfWidth - 4.0f;
        const float Radius = 2.0f + CondensationAmount * 4.0f;
        const float Z = -HalfHeight + 3.2f;
        const FLinearColor Moisture(0.72f, 0.84f, 0.92f, CondensationAmount * 0.19f);
        AddQuad(FVector(LensDepth - 0.35f, Y - Radius, Z - Radius * 0.5f),
                FVector(LensDepth - 0.35f, Y + Radius, Z - Radius * 0.5f),
                FVector(LensDepth - 0.35f, Y + Radius, Z + Radius * 0.5f),
                FVector(LensDepth - 0.35f, Y - Radius, Z + Radius * 0.5f), Moisture);
    }

    if (bGogglesMeshCreated)
    {
        GogglesMesh->UpdateMeshSection_LinearColor(0, Vertices, Normals, UVs, Colors, Tangents);
    }
    else
    {
        GogglesMesh->CreateMeshSection_LinearColor(0, Vertices, Triangles, Normals, UVs, Colors, Tangents, false);
        bGogglesMeshCreated = true;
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
    FInputActionBinding& PauseBinding = PlayerInputComponent->BindAction(
        TEXT("Pause"), IE_Pressed, this, &AArcticPlayerCharacter::TogglePause);
    PauseBinding.bExecuteWhenPaused = true;

    // SetupPlayerInputComponent runs after possession, so the local controller is ready.
    if (APlayerController* Controller = Cast<APlayerController>(GetController()))
    {
        MainMenuWidget = CreateWidget<UArcticMainMenuWidget>(Controller, UArcticMainMenuWidget::StaticClass());
        bMenuCameraTransitionActive = true;
        bMenuCameraReturningToPlayer = false;
        Controller->SetControlRotation(FRotator(-7.0f, 35.0f, 0.0f));
        GetMesh()->SetOwnerNoSee(true);
        if (MainMenuWidget)
        {
            MainMenuWidget->AddToViewport(100);
            Controller->bShowMouseCursor = true;
            FInputModeUIOnly InputMode;
            InputMode.SetWidgetToFocus(MainMenuWidget->TakeWidget());
            InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
            Controller->SetInputMode(InputMode);
            GetCharacterMovement()->DisableMovement();
            Controller->SetIgnoreLookInput(true);
            Controller->SetIgnoreMoveInput(true);
        }
    }
}

void AArcticPlayerCharacter::TogglePause()
{
    if (bPauseRequested)
    {
        ResumeFromPause();
        return;
    }

    APlayerController* PlayerController = Cast<APlayerController>(GetController());
    if (!CameraBoom || !GetWorld() || !PlayerController)
    {
        return;
    }

    bPauseRequested = true;
    bPauseTransitionActive = true;
    PlayerController->SetIgnoreMoveInput(true);
    PlayerController->SetIgnoreLookInput(true);

    if (!PauseWidget)
    {
        PauseWidget = CreateWidget<UArcticPauseWidget>(PlayerController, UArcticPauseWidget::StaticClass());
    }

    if (PauseWidget)
    {
        PauseWidget->AddToViewport(100);
        PlayerController->bShowMouseCursor = true;
        FInputModeUIOnly InputMode;
        InputMode.SetWidgetToFocus(PauseWidget->TakeWidget());
        InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
        PlayerController->SetInputMode(InputMode);
    }

    UGameplayStatics::SetGamePaused(GetWorld(), true);
}

void AArcticPlayerCharacter::StartExploration()
{
    if (APlayerController* Controller = Cast<APlayerController>(GetController()))
    {
        if (MainMenuWidget)
        {
            MainMenuWidget->RemoveFromParent();
            MainMenuWidget = nullptr;
        }
        Controller->bShowMouseCursor = false;
        bMenuCameraTransitionActive = true;
        bMenuCameraReturningToPlayer = true;
        FInputModeGameOnly InputMode;
        InputMode.SetConsumeCaptureMouseDown(true);
        Controller->SetInputMode(InputMode);
        Controller->SetIgnoreLookInput(true);
        Controller->SetIgnoreMoveInput(true);
        GetCharacterMovement()->DisableMovement();
    }
}

void AArcticPlayerCharacter::ResumeFromPause()
{
    APlayerController* PlayerController = Cast<APlayerController>(GetController());
    if (!GetWorld() || !PlayerController)
    {
        return;
    }

    bPauseRequested = false;
    bPauseTransitionActive = true;
    UGameplayStatics::SetGamePaused(GetWorld(), false);

    if (PauseWidget)
    {
        PauseWidget->RemoveFromParent();
    }

    PlayerController->bShowMouseCursor = false;
    PlayerController->SetInputMode(FInputModeGameOnly());
    PlayerController->SetIgnoreMoveInput(false);
    PlayerController->SetIgnoreLookInput(false);
}

void AArcticPlayerCharacter::UpdateMenuCamera(const float DeltaSeconds)
{
    if (!bMenuCameraTransitionActive || !CameraBoom)
    {
        return;
    }

    const float TargetArmLength = bMenuCameraReturningToPlayer ? 0.0f : 900.0f;
    const FVector TargetSocketOffset = bMenuCameraReturningToPlayer
        ? FVector(0.0f, 0.0f, 64.0f)
        : FVector(0.0f, 0.0f, 175.0f);

    CameraBoom->TargetArmLength = FMath::FInterpTo(
        CameraBoom->TargetArmLength, TargetArmLength, DeltaSeconds, 1.15f);
    CameraBoom->SocketOffset = FMath::VInterpTo(
        CameraBoom->SocketOffset, TargetSocketOffset, DeltaSeconds, 1.15f);

    const bool bArmReached = FMath::IsNearlyEqual(CameraBoom->TargetArmLength, TargetArmLength, 2.0f);
    const bool bOffsetReached = CameraBoom->SocketOffset.Equals(TargetSocketOffset, 2.0f);
    if (bArmReached && bOffsetReached)
    {
        CameraBoom->TargetArmLength = TargetArmLength;
        CameraBoom->SocketOffset = TargetSocketOffset;
        bMenuCameraTransitionActive = false;
        if (bMenuCameraReturningToPlayer)
        {
            if (APlayerController* Controller = Cast<APlayerController>(GetController()))
            {
                Controller->SetIgnoreLookInput(false);
                Controller->SetIgnoreMoveInput(false);
            }
            GetCharacterMovement()->SetMovementMode(MOVE_Walking);
        }
    }
}

void AArcticPlayerCharacter::UpdatePauseCamera(const float DeltaSeconds)
{
    if (!CameraBoom || !bPauseTransitionActive)
    {
        return;
    }

    const float TargetLength = bPauseRequested ? 260.0f : 0.0f;
    CameraBoom->TargetArmLength = FMath::FInterpTo(
        CameraBoom->TargetArmLength, TargetLength, DeltaSeconds, 3.2f);

    if (FMath::IsNearlyEqual(CameraBoom->TargetArmLength, TargetLength, 1.0f))
    {
        CameraBoom->TargetArmLength = TargetLength;
        bPauseTransitionActive = false;
    }
}

void AArcticPlayerCharacter::SetMouseSensitivity(const float Value)
{
    MouseSensitivity = FMath::Clamp(Value, 0.2f, 2.5f);
    SaveConfig();
}

void AArcticPlayerCharacter::SetCameraFieldOfView(const float Value)
{
    CameraFieldOfView = FMath::Clamp(Value, 70.0f, 110.0f);
    if (FirstPersonCamera)
    {
        FirstPersonCamera->SetFieldOfView(CameraFieldOfView);
    }
    SaveConfig();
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
    AddControllerYawInput(Value * MouseSensitivity);
}

void AArcticPlayerCharacter::LookUp(const float Value)
{
    AddControllerPitchInput(Value * MouseSensitivity);
}
