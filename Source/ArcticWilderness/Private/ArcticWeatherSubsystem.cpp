#include "ArcticWeatherSubsystem.h"

void UArcticWeatherSubsystem::SetWindState(const FVector Direction, const float Speed, const float Gust)
{
    WindDirection = Direction.GetSafeNormal();
    WindSpeed = FMath::Max(0.0f, Speed);
    GustIntensity = FMath::Clamp(Gust, 0.0f, 1.0f);
}
