#include "ArcticWeatherSubsystem.h"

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
