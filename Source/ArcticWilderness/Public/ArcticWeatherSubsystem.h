#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "ArcticWeatherSubsystem.generated.h"

/**
 * Shared environmental state. Snow, foliage, audio, and camera systems should
 * consume this common wind/weather source instead of maintaining conflicting values.
 */
UCLASS()
class ARCTICWILDERNESS_API UArcticWeatherSubsystem : public UWorldSubsystem
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintPure, Category = "Arctic|Weather")
    FVector GetWindDirection() const { return WindDirection; }

    UFUNCTION(BlueprintPure, Category = "Arctic|Weather")
    float GetWindSpeed() const { return WindSpeed; }

    UFUNCTION(BlueprintPure, Category = "Arctic|Weather")
    float GetGustIntensity() const { return GustIntensity; }

    UFUNCTION(BlueprintCallable, Category = "Arctic|Weather")
    void SetWindState(FVector Direction, float Speed, float Gust);

protected:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Arctic|Weather", meta = (ClampMin = "0.0"))
    FVector WindDirection = FVector(1.0f, 0.0f, 0.0f);

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Arctic|Weather", meta = (ClampMin = "0.0"))
    float WindSpeed = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Arctic|Weather", meta = (ClampMin = "0.0", ClampMax = "1.0"))
    float GustIntensity = 0.0f;
};
