#include "ArcticWeatherSubsystem.h"

void UArcticWeatherSubsystem::SetWindState(const FVector Direction, const float Speed, const float Gust)
{
    WindDirection = Direction.GetSafeNormal();
    WindSpeed = FMath::Max(0.0f, Speed);
    GustIntensity = FMath::Clamp(Gust, 0.0f, 1.0f);
}

void UArcticWeatherSubsystem::SetForestShelter(const float TargetShelter, const float DeltaSeconds)
{
    const float ClampedTarget = FMath::Clamp(TargetShelter, 0.0f, 1.0f);
    // Smooth both entering and leaving the forest to avoid abrupt weather changes.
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
