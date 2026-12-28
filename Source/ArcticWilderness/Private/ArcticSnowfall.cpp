#include "ArcticSnowfall.h"

#include "ArcticWeatherSubsystem.h"
#include "ProceduralMeshComponent.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"

AArcticSnowfall::AArcticSnowfall()
{
    PrimaryActorTick.bCanEverTick = true;
    SnowMesh = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("SnowParticles"));
    SetRootComponent(SnowMesh);
    SnowMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    SnowMesh->SetCastShadow(false);
}

void AArcticSnowfall::BeginPlay()
{
    Super::BeginPlay();

    Particles.SetNum(ParticleCount);
    for (FSnowParticle& Particle : Particles)
    {
        ResetParticle(Particle, true);
    }

    RebuildSnowMesh(FVector::RightVector, FVector::ForwardVector, 0.0f, 0.32f);
}

void AArcticSnowfall::ResetParticle(FSnowParticle& Particle, const bool bRandomHeight)
{
    Particle.Position.X = FMath::FRandRange(-FieldHalfWidth, FieldHalfWidth);
    Particle.Position.Y = FMath::FRandRange(-FieldHalfWidth, FieldHalfWidth);
    Particle.Position.Z = bRandomHeight
        ? FMath::FRandRange(0.0f, FieldHeight)
        : FieldHeight + FMath::FRandRange(100.0f, 700.0f);
    Particle.Length = FMath::FRandRange(10.0f, 26.0f);
    Particle.Width = FMath::FRandRange(1.0f, 2.4f);
    Particle.FallSpeed = FMath::FRandRange(390.0f, 690.0f);
}

void AArcticSnowfall::Tick(const float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    UWorld* World = GetWorld();
    if (!World)
    {
        return;
    }

    APawn* PlayerPawn = World->GetFirstPlayerController()
        ? World->GetFirstPlayerController()->GetPawn()
        : nullptr;

    if (PlayerPawn)
    {
        SetActorLocation(PlayerPawn->GetActorLocation() + FVector(0.0f, 0.0f, 700.0f));
    }

    FVector WindDirection(1.0f, 0.22f, 0.0f);
    float WindSpeed = 480.0f;
    float Gust = 0.32f;
    float Shelter = 0.0f;
    float SnowfallIntensity = 0.32f;

    if (const UArcticWeatherSubsystem* Weather = World->GetSubsystem<UArcticWeatherSubsystem>())
    {
        const FArcticWeatherSample LocalWeather = Weather->GetWeatherAtLocation(
            PlayerPawn ? PlayerPawn->GetActorLocation() : GetActorLocation());
        WindDirection = LocalWeather.WindDirection;
        WindSpeed = LocalWeather.WindSpeed;
        Gust = LocalWeather.GustIntensity;
        Shelter = Weather->GetForestShelter();
        SnowfallIntensity = LocalWeather.SnowfallIntensity;
    }

    const float GustWave = 1.0f + Gust * (0.35f + 0.25f * FMath::Sin(World->GetTimeSeconds() * 1.7f));
    const FVector WindVelocity = WindDirection * WindSpeed * GustWave;

    for (FSnowParticle& Particle : Particles)
    {
        Particle.Position -= WindVelocity * DeltaSeconds;
        Particle.Position.Z -= Particle.FallSpeed * (1.0f - Shelter * 0.18f) * DeltaSeconds;

        if (Particle.Position.Z < -900.0f
            || FMath::Abs(Particle.Position.X) > FieldHalfWidth * 1.25f
            || FMath::Abs(Particle.Position.Y) > FieldHalfWidth * 1.25f)
        {
            ResetParticle(Particle, false);
        }
    }

    FVector CameraRight = FVector::RightVector;
    FVector CameraForward = FVector::ForwardVector;
    if (APlayerController* PC = World->GetFirstPlayerController())
    {
        FRotator ViewRotation;
        FVector ViewLocation;
        PC->GetPlayerViewPoint(ViewLocation, ViewRotation);
        CameraRight = FRotationMatrix(ViewRotation).GetUnitAxis(EAxis::Y);
        CameraForward = FRotationMatrix(ViewRotation).GetUnitAxis(EAxis::X);
    }

    RebuildSnowMesh(CameraRight, CameraForward, Shelter, SnowfallIntensity);
}

void AArcticSnowfall::RebuildSnowMesh(const FVector& CameraRight, const FVector& CameraForward, const float ShelterFactor, const float SnowfallIntensity)
{
    TArray<FVector> Vertices;
    TArray<int32> Triangles;
    TArray<FVector> Normals;
    TArray<FVector2D> UVs;
    TArray<FLinearColor> Colors;

    Vertices.Reserve(Particles.Num() * 4);
    Triangles.Reserve(Particles.Num() * 6);
    Normals.Reserve(Particles.Num() * 4);
    UVs.Reserve(Particles.Num() * 4);
    Colors.Reserve(Particles.Num() * 4);

    const FVector FacingNormal = -CameraForward;
    for (const FSnowParticle& Particle : Particles)
    {
        const int32 Base = Vertices.Num();
        const FVector Center = Particle.Position;
        const FVector Side = CameraRight * Particle.Width;
        const FVector LongAxis = FVector(0.0f, 0.0f, Particle.Length * 0.5f)
            - CameraForward * (Particle.Length * 0.18f);

        Vertices.Add(Center - Side - LongAxis);
        Vertices.Add(Center + Side - LongAxis);
        Vertices.Add(Center + Side + LongAxis);
        Vertices.Add(Center - Side + LongAxis);

        Triangles.Add(Base);
        Triangles.Add(Base + 1);
        Triangles.Add(Base + 2);
        Triangles.Add(Base);
        Triangles.Add(Base + 2);
        Triangles.Add(Base + 3);

        for (int32 Vertex = 0; Vertex < 4; ++Vertex)
        {
            Normals.Add(FacingNormal);
            Colors.Add(FLinearColor(0.92f, 0.97f, 1.0f, FMath::Clamp(SnowfallIntensity, 0.0f, 1.0f) * (1.0f - FMath::Clamp(ShelterFactor, 0.0f, 1.0f) * 0.48f)));
        }
        UVs.Append({ FVector2D(0.0f, 0.0f), FVector2D(1.0f, 0.0f),
            FVector2D(1.0f, 1.0f), FVector2D(0.0f, 1.0f) });
    }

    if (!bMeshCreated)
    {
        SnowMesh->CreateMeshSection_LinearColor(0, Vertices, Triangles, Normals, UVs, Colors, {}, false);
        bMeshCreated = true;
    }
    else
    {
        SnowMesh->UpdateMeshSection_LinearColor(0, Vertices, Normals, UVs, Colors);
    }
}
