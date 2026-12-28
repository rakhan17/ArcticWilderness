#include "ArcticAudioEnvironment.h"

#include "ArcticWeatherSubsystem.h"
#include "Components/AudioComponent.h"
#include "Components/SceneComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Pawn.h"
#include "Sound/SoundBase.h"

AArcticAudioEnvironment::AArcticAudioEnvironment()
{
    PrimaryActorTick.bCanEverTick = true;

    USceneComponent* Root = CreateDefaultSubobject<USceneComponent>(TEXT("AudioEnvironmentRoot"));
    SetRootComponent(Root);

    OpenWindLoop = CreateDefaultSubobject<UAudioComponent>(TEXT("OpenWindLoop"));
    OpenWindLoop->SetupAttachment(Root);
    OpenWindLoop->bAutoActivate = false;
    OpenWindLoop->bAllowSpatialization = false;

    ForestWindLoop = CreateDefaultSubobject<UAudioComponent>(TEXT("ForestWindLoop"));
    ForestWindLoop->SetupAttachment(Root);
    ForestWindLoop->bAutoActivate = false;
    ForestWindLoop->bAllowSpatialization = false;

    SnowfallAmbienceLoop = CreateDefaultSubobject<UAudioComponent>(TEXT("SnowfallAmbienceLoop"));
    SnowfallAmbienceLoop->SetupAttachment(Root);
    SnowfallAmbienceLoop->bAutoActivate = false;
    SnowfallAmbienceLoop->bAllowSpatialization = false;

    FrozenLakeAmbienceLoop = CreateDefaultSubobject<UAudioComponent>(TEXT("FrozenLakeAmbienceLoop"));
    FrozenLakeAmbienceLoop->SetupAttachment(Root);
    FrozenLakeAmbienceLoop->bAutoActivate = false;
    FrozenLakeAmbienceLoop->bAllowSpatialization = false;
}

void AArcticAudioEnvironment::BeginPlay()
{
    Super::BeginPlay();
    StartLoop(OpenWindLoop, OpenWindSound);
    StartLoop(ForestWindLoop, ForestWindSound);
    StartLoop(SnowfallAmbienceLoop, SnowfallAmbienceSound);
    StartLoop(FrozenLakeAmbienceLoop, FrozenLakeAmbienceSound);
}

void AArcticAudioEnvironment::StartLoop(UAudioComponent* Component, USoundBase* Sound)
{
    if (!Component || !Sound)
    {
        return;
    }

    Component->SetSound(Sound);
    Component->SetVolumeMultiplier(0.0f);
    Component->Play(0.0f);
}

void AArcticAudioEnvironment::UpdateLoop(
    UAudioComponent* Component,
    const float TargetVolume,
    const float DeltaSeconds,
    float& CurrentVolume)
{
    if (!Component || !Component->GetSound())
    {
        return;
    }

    CurrentVolume = FMath::FInterpTo(
        CurrentVolume, FMath::Clamp(TargetVolume, 0.0f, 1.0f),
        DeltaSeconds, 1.8f);
    Component->SetVolumeMultiplier(CurrentVolume);
}

void AArcticAudioEnvironment::Tick(const float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    UWorld* World = GetWorld();
    if (!World || DeltaSeconds <= 0.0f)
    {
        return;
    }

    APawn* PlayerPawn = World->GetFirstPlayerController()
        ? World->GetFirstPlayerController()->GetPawn()
        : nullptr;
    if (!PlayerPawn)
    {
        return;
    }

    const UArcticWeatherSubsystem* Weather = World->GetSubsystem<UArcticWeatherSubsystem>();
    const FArcticWeatherSample LocalWeather = Weather
        ? Weather->GetWeatherAtLocation(PlayerPawn->GetActorLocation())
        : FArcticWeatherSample();

    const float WindExposure = FMath::Clamp(LocalWeather.WindSpeed / 920.0f, 0.0f, 1.0f);
    const float GustFactor = FMath::Clamp(LocalWeather.GustIntensity, 0.0f, 1.0f);
    const float ForestShelter = Weather ? Weather->GetForestShelter() : 0.0f;
    const float Snowfall = FMath::Clamp(LocalWeather.SnowfallIntensity, 0.0f, 1.0f);

    const float OpenWindVolume = FMath::Clamp(
        0.025f + WindExposure * (0.48f + GustFactor * 0.32f), 0.0f, 0.85f)
        * (1.0f - ForestShelter * 0.78f);
    const float ForestWindVolume = FMath::Clamp(
        ForestShelter * (0.10f + WindExposure * 0.22f), 0.0f, 0.34f);
    const float SnowfallVolume = Snowfall * FMath::Lerp(0.10f, 0.38f, WindExposure);

    const FVector PlayerLocation = PlayerPawn->GetActorLocation();
    const float LakeDistance = FVector2D(
        PlayerLocation.X - FrozenLakeCenter.X,
        PlayerLocation.Y - FrozenLakeCenter.Y).Size();
    const float LakeBlend = 1.0f - FMath::SmoothStep(
        FrozenLakeAudioRadius * 0.72f, FrozenLakeAudioRadius, LakeDistance);

    UpdateLoop(OpenWindLoop, OpenWindVolume, DeltaSeconds, OpenWindCurrentVolume);
    UpdateLoop(ForestWindLoop, ForestWindVolume, DeltaSeconds, ForestWindCurrentVolume);
    UpdateLoop(SnowfallAmbienceLoop, SnowfallVolume, DeltaSeconds, SnowfallCurrentVolume);
    UpdateLoop(FrozenLakeAmbienceLoop, LakeBlend * 0.32f, DeltaSeconds, FrozenLakeCurrentVolume);
}

void AArcticAudioEnvironment::PlaySnowFootstep(
    const FVector& Location, const float MovementSpeed)
{
    if (SnowFootstepSound)
    {
        const float Pitch = FMath::Clamp(MovementSpeed / 180.0f, 0.88f, 1.16f);
        UGameplayStatics::PlaySoundAtLocation(
            this, SnowFootstepSound, Location, 0.62f, Pitch);
    }
}

void AArcticAudioEnvironment::PlaySnowTrail(
    const FVector& Location, const float MovementSpeed)
{
    if (SnowTrailSound)
    {
        const float Volume = FMath::Clamp(MovementSpeed / 520.0f, 0.25f, 0.85f);
        UGameplayStatics::PlaySoundAtLocation(
            this, SnowTrailSound, Location, Volume, FMath::FRandRange(0.92f, 1.06f));
    }
}

void AArcticAudioEnvironment::PlayIceCrack(
    const FVector& Location, const float Stress)
{
    if (IceCrackSound)
    {
        UGameplayStatics::PlaySoundAtLocation(
            this, IceCrackSound, Location,
            FMath::Lerp(0.35f, 0.95f, FMath::Clamp(Stress, 0.0f, 1.0f)),
            FMath::FRandRange(0.88f, 1.08f));
    }
}

void AArcticAudioEnvironment::PlayTreeSnowShedding(
    const FVector& Location, const float GustIntensity)
{
    if (TreeSnowSheddingSound)
    {
        UGameplayStatics::PlaySoundAtLocation(
            this, TreeSnowSheddingSound, Location,
            FMath::Lerp(0.18f, 0.52f, FMath::Clamp(GustIntensity, 0.0f, 1.0f)),
            FMath::FRandRange(0.90f, 1.12f));
    }
}
