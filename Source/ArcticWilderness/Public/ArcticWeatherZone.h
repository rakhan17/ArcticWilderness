#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ArcticWeatherSubsystem.h"
#include "ArcticWeatherZone.generated.h"

class UBoxComponent;

/** A soft-edged local weather region. Influence fades to the global weather outside its bounds. */
UCLASS()
class ARCTICWILDERNESS_API AArcticWeatherZone : public AActor
{
    GENERATED_BODY()

public:
    AArcticWeatherZone();

    float GetInfluenceAtLocation(const FVector& WorldLocation) const;
    void ConfigureZone(EArcticWeatherPreset Preset, int32 InPriority);
    EArcticWeatherPreset GetPreset() const { return WeatherPreset; }
    int32 GetPriority() const { return Priority; }

protected:
    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
    UPROPERTY(VisibleAnywhere, Category = "Arctic|Weather")
    TObjectPtr<UBoxComponent> ZoneBounds;

    UPROPERTY(EditAnywhere, Category = "Arctic|Weather")
    EArcticWeatherPreset WeatherPreset = EArcticWeatherPreset::Blizzard;

    UPROPERTY(EditAnywhere, Category = "Arctic|Weather", meta = (ClampMin = "0", ClampMax = "100"))
    int32 Priority = 10;

    UPROPERTY(EditAnywhere, Category = "Arctic|Weather", meta = (ClampMin = "0.0"))
    float BlendDistance = 6500.0f;
};
