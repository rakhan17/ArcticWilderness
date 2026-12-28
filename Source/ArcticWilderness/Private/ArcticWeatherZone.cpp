#include "ArcticWeatherZone.h"

#include "ArcticWeatherSubsystem.h"
#include "Components/BoxComponent.h"
#include "Engine/World.h"

AArcticWeatherZone::AArcticWeatherZone()
{
    PrimaryActorTick.bCanEverTick = false;
    ZoneBounds = CreateDefaultSubobject<UBoxComponent>(TEXT("WeatherZoneBounds"));
    SetRootComponent(ZoneBounds);
    ZoneBounds->SetBoxExtent(FVector(18000.0f, 16000.0f, 6000.0f));
    ZoneBounds->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    ZoneBounds->SetGenerateOverlapEvents(false);
    ZoneBounds->SetHiddenInGame(true);
}

void AArcticWeatherZone::BeginPlay()
{
    Super::BeginPlay();
    if (UWorld* World = GetWorld())
    {
        if (UArcticWeatherSubsystem* Weather = World->GetSubsystem<UArcticWeatherSubsystem>())
        {
            Weather->RegisterWeatherZone(this);
        }
    }
}

void AArcticWeatherZone::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    if (UWorld* World = GetWorld())
    {
        if (UArcticWeatherSubsystem* Weather = World->GetSubsystem<UArcticWeatherSubsystem>())
        {
            Weather->UnregisterWeatherZone(this);
        }
    }
    Super::EndPlay(EndPlayReason);
}

float AArcticWeatherZone::GetInfluenceAtLocation(const FVector& WorldLocation) const
{
    if (!ZoneBounds)
    {
        return 0.0f;
    }

    const FVector Local = ZoneBounds->GetComponentTransform().InverseTransformPosition(WorldLocation);
    const FVector Extent = ZoneBounds->GetScaledBoxExtent();
    const FVector Outside(
        FMath::Max(FMath::Abs(Local.X) - Extent.X, 0.0f),
        FMath::Max(FMath::Abs(Local.Y) - Extent.Y, 0.0f),
        FMath::Max(FMath::Abs(Local.Z) - Extent.Z, 0.0f));
    const float DistanceOutside = Outside.Size();

    if (DistanceOutside <= KINDA_SMALL_NUMBER)
    {
        return 1.0f;
    }
    if (BlendDistance <= KINDA_SMALL_NUMBER || DistanceOutside >= BlendDistance)
    {
        return 0.0f;
    }

    const float Fade = 1.0f - DistanceOutside / BlendDistance;
    return Fade * Fade * (3.0f - 2.0f * Fade);
}

void AArcticWeatherZone::ConfigureZone(const EArcticWeatherPreset Preset, const int32 InPriority)
{
    WeatherPreset = Preset;
    Priority = FMath::Clamp(InPriority, 0, 100);
}
