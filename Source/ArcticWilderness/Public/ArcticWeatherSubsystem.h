#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"

#include "ArcticWeatherSubsystem.generated.h"

class AArcticWeatherZone;

struct FArcticWeatherSample
{
    FVector WindDirection = FVector(1.0f, 0.22f, 0.0f);
    float WindSpeed = 320.0f;
    float GustIntensity = 0.20f;
    float AirTemperatureC = -18.0f;
    float SnowfallIntensity = 0.32f;
    float Visibility = 0.82f;
    float ZoneInfluence = 0.0f;
};

UENUM(BlueprintType)
enum class EArcticWeatherPreset : uint8
{
    Clear UMETA(DisplayName = "Clear"),
    LightSnow UMETA(DisplayName = "Light Snow"),
    Snowfall UMETA(DisplayName = "Snowfall"),
    Blizzard UMETA(DisplayName = "Blizzard")
};

/**
 * Shared regional weather state. All environmental systems read the same
 * smoothed values so wind, snow, vegetation, visibility, and player response
 * transition together.
 */
UCLASS()
class ARCTICWILDERNESS_API UArcticWeatherSubsystem : public UWorldSubsystem
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintPure, Category = "Arctic|Weather")
    FVector GetWindDirection() const { return WindDirection; }

    UFUNCTION(BlueprintPure, Category = "Arctic|Weather")
    float GetWindSpeed() const { return WindSpeed * (1.0f - ForestShelter * 0.68f); }

    UFUNCTION(BlueprintPure, Category = "Arctic|Weather")
    float GetBaseWindSpeed() const { return WindSpeed; }

    UFUNCTION(BlueprintPure, Category = "Arctic|Weather")
    float GetGustIntensity() const { return GustIntensity * (1.0f - ForestShelter * 0.72f); }

    UFUNCTION(BlueprintPure, Category = "Arctic|Weather")
    float GetBaseGustIntensity() const { return GustIntensity; }

    UFUNCTION(BlueprintPure, Category = "Arctic|Weather")
    float GetForestShelter() const { return ForestShelter; }

    UFUNCTION(BlueprintPure, Category = "Arctic|Weather")
    float GetAirTemperatureC() const { return AirTemperatureC; }

    UFUNCTION(BlueprintPure, Category = "Arctic|Weather")
    float GetSnowfallIntensity() const { return SnowfallIntensity; }

    UFUNCTION(BlueprintPure, Category = "Arctic|Weather")
    float GetWeatherVisibility() const { return WeatherVisibility; }

    UFUNCTION(BlueprintPure, Category = "Arctic|Weather")
    EArcticWeatherPreset GetWeatherPreset() const { return CurrentWeatherPreset; }

    UFUNCTION(BlueprintCallable, Category = "Arctic|Weather")
    void SetWeatherPreset(EArcticWeatherPreset Preset, float TransitionSeconds = 18.0f);

    /** Called by the world director to advance the shared transition. */
    void AdvanceWeather(float DeltaSeconds);

    void RegisterWeatherZone(AArcticWeatherZone* Zone);
    void UnregisterWeatherZone(AArcticWeatherZone* Zone);
    FArcticWeatherSample GetWeatherAtLocation(const FVector& WorldLocation) const;

    UFUNCTION(BlueprintCallable, Category = "Arctic|Weather")
    void SetSnowfallIntensity(float Intensity);

    UFUNCTION(BlueprintCallable, Category = "Arctic|Weather")
    void SetAirTemperatureC(float TemperatureC);

    UFUNCTION(BlueprintCallable, Category = "Arctic|Weather")
    void SetForestShelter(float TargetShelter, float DeltaSeconds);

    UFUNCTION(BlueprintCallable, Category = "Arctic|Weather")
    void SetWindState(FVector Direction, float Speed, float Gust);

protected:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Arctic|Weather")
    EArcticWeatherPreset CurrentWeatherPreset = EArcticWeatherPreset::LightSnow;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Arctic|Weather")
    FVector WindDirection = FVector(1.0f, 0.22f, 0.0f);

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Arctic|Weather", meta = (ClampMin = "0.0"))
    float WindSpeed = 320.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Arctic|Weather", meta = (ClampMin = "0.0", ClampMax = "1.0"))
    float GustIntensity = 0.20f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Arctic|Weather", meta = (ClampMin = "0.0", ClampMax = "1.0"))
    float ForestShelter = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Arctic|Weather", meta = (ClampMin = "-80.0", ClampMax = "20.0"))
    float AirTemperatureC = -18.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Arctic|Weather", meta = (ClampMin = "0.0", ClampMax = "1.0"))
    float SnowfallIntensity = 0.32f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Arctic|Weather", meta = (ClampMin = "0.0", ClampMax = "1.0"))
    float WeatherVisibility = 0.82f;

private:
    FVector TargetWindDirection = FVector(1.0f, 0.22f, 0.0f);
    float TargetWindSpeed = 320.0f;
    float TargetGustIntensity = 0.20f;
    float TargetAirTemperatureC = -18.0f;
    float TargetSnowfallIntensity = 0.32f;
    float TargetWeatherVisibility = 0.82f;
    float WeatherTransitionDuration = 18.0f;
    TArray<TWeakObjectPtr<AArcticWeatherZone>> WeatherZones;
};
