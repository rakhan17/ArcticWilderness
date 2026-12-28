#include "ArcticWeatherSubsystem.h"
#include "ArcticWeatherZone.h"

void UArcticWeatherSubsystem::SetWeatherPreset(
    const EArcticWeatherPreset Preset,
    const float TransitionSeconds)
{
    CurrentWeatherPreset = Preset;
    WeatherTransitionDuration = FMath::Max(0.0f, TransitionSeconds);

    switch (Preset)
    {
    case EArcticWeatherPreset::Clear:
        TargetWindDirection = FVector(0.72f, 0.69f, 0.0f).GetSafeNormal();
        TargetWindSpeed = 110.0f;
        TargetGustIntensity = 0.06f;
        TargetAirTemperatureC = -13.0f;
        TargetSnowfallIntensity = 0.0f;
        TargetWeatherVisibility = 1.0f;
        break;

    case EArcticWeatherPreset::LightSnow:
        TargetWindDirection = FVector(1.0f, 0.22f, 0.0f).GetSafeNormal();
        TargetWindSpeed = 320.0f;
        TargetGustIntensity = 0.20f;
        TargetAirTemperatureC = -18.0f;
        TargetSnowfallIntensity = 0.32f;
        TargetWeatherVisibility = 0.82f;
        break;

    case EArcticWeatherPreset::Snowfall:
        TargetWindDirection = FVector(0.88f, -0.48f, 0.0f).GetSafeNormal();
        TargetWindSpeed = 540.0f;
        TargetGustIntensity = 0.43f;
        TargetAirTemperatureC = -21.0f;
        TargetSnowfallIntensity = 0.72f;
        TargetWeatherVisibility = 0.56f;
        break;

    case EArcticWeatherPreset::Blizzard:
        TargetWindDirection = FVector(0.54f, -0.84f, 0.0f).GetSafeNormal();
        TargetWindSpeed = 920.0f;
        TargetGustIntensity = 0.92f;
        TargetAirTemperatureC = -27.0f;
        TargetSnowfallIntensity = 1.0f;
        TargetWeatherVisibility = 0.16f;
        break;

    default:
        break;
    }

    if (WeatherTransitionDuration <= KINDA_SMALL_NUMBER)
    {
        WindDirection = TargetWindDirection;
        WindSpeed = TargetWindSpeed;
        GustIntensity = TargetGustIntensity;
        AirTemperatureC = TargetAirTemperatureC;
        SnowfallIntensity = TargetSnowfallIntensity;
        WeatherVisibility = TargetWeatherVisibility;
    }
}

void UArcticWeatherSubsystem::AdvanceWeather(const float DeltaSeconds)
{
    if (DeltaSeconds <= 0.0f || WeatherTransitionDuration <= KINDA_SMALL_NUMBER)
    {
        return;
    }

    const float InterpSpeed = 3.0f / WeatherTransitionDuration;
    const FVector Direction = FMath::VInterpTo(
        WindDirection, TargetWindDirection, DeltaSeconds, InterpSpeed).GetSafeNormal();
    WindDirection = Direction.IsNearlyZero() ? TargetWindDirection : Direction;
    WindSpeed = FMath::FInterpTo(WindSpeed, TargetWindSpeed, DeltaSeconds, InterpSpeed);
    GustIntensity = FMath::FInterpTo(GustIntensity, TargetGustIntensity, DeltaSeconds, InterpSpeed);
    AirTemperatureC = FMath::FInterpTo(AirTemperatureC, TargetAirTemperatureC, DeltaSeconds, InterpSpeed);
    SnowfallIntensity = FMath::FInterpTo(SnowfallIntensity, TargetSnowfallIntensity, DeltaSeconds, InterpSpeed);
    WeatherVisibility = FMath::FInterpTo(WeatherVisibility, TargetWeatherVisibility, DeltaSeconds, InterpSpeed);
}

void UArcticWeatherSubsystem::SetWindState(const FVector Direction, const float Speed, const float Gust)
{
    WindDirection = Direction.GetSafeNormal();
    WindSpeed = FMath::Max(0.0f, Speed);
    GustIntensity = FMath::Clamp(Gust, 0.0f, 1.0f);
}

void UArcticWeatherSubsystem::SetForestShelter(const float TargetShelter, const float DeltaSeconds)
{
    const float ClampedTarget = FMath::Clamp(TargetShelter, 0.0f, 1.0f);
    ForestShelter = FMath::FInterpTo(ForestShelter, ClampedTarget, FMath::Max(0.0f, DeltaSeconds), 1.8f);
}

void UArcticWeatherSubsystem::SetAirTemperatureC(const float TemperatureC)
{
    AirTemperatureC = FMath::Clamp(TemperatureC, -80.0f, 20.0f);
}

void UArcticWeatherSubsystem::SetSnowfallIntensity(const float Intensity)
{
    SnowfallIntensity = FMath::Clamp(Intensity, 0.0f, 1.0f);
}

void UArcticWeatherSubsystem::RegisterWeatherZone(AArcticWeatherZone* Zone)
{
    if (IsValid(Zone))
    {
        WeatherZones.AddUnique(Zone);
    }
}

void UArcticWeatherSubsystem::UnregisterWeatherZone(AArcticWeatherZone* Zone)
{
    WeatherZones.RemoveAll([Zone](const TWeakObjectPtr<AArcticWeatherZone>& Entry)
    {
        return !Entry.IsValid() || Entry.Get() == Zone;
    });
}

FArcticWeatherSample UArcticWeatherSubsystem::GetWeatherAtLocation(const FVector& WorldLocation) const
{
    FArcticWeatherSample Sample;
    Sample.WindDirection = WindDirection.GetSafeNormal2D();
    Sample.WindSpeed = GetWindSpeed();
    Sample.GustIntensity = GetGustIntensity();
    Sample.AirTemperatureC = AirTemperatureC;
    Sample.SnowfallIntensity = SnowfallIntensity;
    Sample.Visibility = WeatherVisibility;

    const AArcticWeatherZone* BestZone = nullptr;
    float BestInfluence = 0.0f;
    int32 BestPriority = MIN_int32;

    for (const TWeakObjectPtr<AArcticWeatherZone>& Entry : WeatherZones)
    {
        const AArcticWeatherZone* Zone = Entry.Get();
        if (!IsValid(Zone))
        {
            continue;
        }
        const float Influence = Zone->GetInfluenceAtLocation(WorldLocation);
        if (Influence > 0.001f &&
            (Zone->GetPriority() > BestPriority ||
             (Zone->GetPriority() == BestPriority && Influence > BestInfluence)))
        {
            BestZone = Zone;
            BestInfluence = Influence;
            BestPriority = Zone->GetPriority();
        }
    }

    if (!BestZone || BestInfluence <= 0.0f)
    {
        return Sample;
    }

    FVector ZoneWind(1.0f, 0.22f, 0.0f);
    float ZoneSpeed = 320.0f;
    float ZoneGust = 0.20f;
    float ZoneTemperature = -18.0f;
    float ZoneSnowfall = 0.32f;
    float ZoneVisibility = 0.82f;

    switch (BestZone->GetPreset())
    {
    case EArcticWeatherPreset::Clear:
        ZoneWind = FVector(0.72f, 0.69f, 0.0f).GetSafeNormal();
        ZoneSpeed = 110.0f; ZoneGust = 0.06f; ZoneTemperature = -13.0f;
        ZoneSnowfall = 0.0f; ZoneVisibility = 1.0f;
        break;
    case EArcticWeatherPreset::LightSnow:
        ZoneWind = FVector(1.0f, 0.22f, 0.0f).GetSafeNormal();
        ZoneSpeed = 320.0f; ZoneGust = 0.20f; ZoneTemperature = -18.0f;
        ZoneSnowfall = 0.32f; ZoneVisibility = 0.82f;
        break;
    case EArcticWeatherPreset::Snowfall:
        ZoneWind = FVector(0.88f, -0.48f, 0.0f).GetSafeNormal();
        ZoneSpeed = 540.0f; ZoneGust = 0.43f; ZoneTemperature = -21.0f;
        ZoneSnowfall = 0.72f; ZoneVisibility = 0.56f;
        break;
    case EArcticWeatherPreset::Blizzard:
        ZoneWind = FVector(0.54f, -0.84f, 0.0f).GetSafeNormal();
        ZoneSpeed = 920.0f; ZoneGust = 0.92f; ZoneTemperature = -27.0f;
        ZoneSnowfall = 1.0f; ZoneVisibility = 0.16f;
        break;
    default:
        break;
    }

    Sample.WindDirection = FMath::Lerp(Sample.WindDirection, ZoneWind, BestInfluence).GetSafeNormal2D();
    Sample.WindSpeed = FMath::Lerp(Sample.WindSpeed, ZoneSpeed, BestInfluence);
    Sample.GustIntensity = FMath::Lerp(Sample.GustIntensity, ZoneGust, BestInfluence);
    Sample.AirTemperatureC = FMath::Lerp(Sample.AirTemperatureC, ZoneTemperature, BestInfluence);
    Sample.SnowfallIntensity = FMath::Lerp(Sample.SnowfallIntensity, ZoneSnowfall, BestInfluence);
    Sample.Visibility = FMath::Lerp(Sample.Visibility, ZoneVisibility, BestInfluence);
    Sample.ZoneInfluence = BestInfluence;
    return Sample;
}
