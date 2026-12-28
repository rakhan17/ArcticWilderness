#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ArcticAudioEnvironment.generated.h"

class UAudioComponent;
class USoundBase;

/**
 * Central environmental audio mixer. Sound assets are assigned in an Unreal
 * Blueprint subclass; this C++ layer handles weather-aware levels and events.
 */
UCLASS()
class ARCTICWILDERNESS_API AArcticAudioEnvironment : public AActor
{
    GENERATED_BODY()

public:
    AArcticAudioEnvironment();

    virtual void Tick(float DeltaSeconds) override;

    UFUNCTION(BlueprintCallable, Category = "Arctic|Audio")
    void PlaySnowFootstep(const FVector& Location, float MovementSpeed = 180.0f);

    UFUNCTION(BlueprintCallable, Category = "Arctic|Audio")
    void PlaySnowTrail(const FVector& Location, float MovementSpeed = 320.0f);

    UFUNCTION(BlueprintCallable, Category = "Arctic|Audio")
    void PlayIceCrack(const FVector& Location, float Stress = 0.5f);

    UFUNCTION(BlueprintCallable, Category = "Arctic|Audio")
    void PlayTreeSnowShedding(const FVector& Location, float GustIntensity = 0.5f);

protected:
    virtual void BeginPlay() override;

private:
    void StartLoop(UAudioComponent* Component, USoundBase* Sound);
    void UpdateLoop(UAudioComponent* Component, float TargetVolume, float DeltaSeconds, float& CurrentVolume);

    UPROPERTY(EditDefaultsOnly, Category = "Arctic|Audio|Loops")
    TObjectPtr<USoundBase> OpenWindSound;

    UPROPERTY(EditDefaultsOnly, Category = "Arctic|Audio|Loops")
    TObjectPtr<USoundBase> ForestWindSound;

    UPROPERTY(EditDefaultsOnly, Category = "Arctic|Audio|Loops")
    TObjectPtr<USoundBase> SnowfallAmbienceSound;

    UPROPERTY(EditDefaultsOnly, Category = "Arctic|Audio|Loops")
    TObjectPtr<USoundBase> FrozenLakeAmbienceSound;

    UPROPERTY(EditDefaultsOnly, Category = "Arctic|Audio|Events")
    TObjectPtr<USoundBase> SnowFootstepSound;

    UPROPERTY(EditDefaultsOnly, Category = "Arctic|Audio|Events")
    TObjectPtr<USoundBase> SnowTrailSound;

    UPROPERTY(EditDefaultsOnly, Category = "Arctic|Audio|Events")
    TObjectPtr<USoundBase> IceCrackSound;

    UPROPERTY(EditDefaultsOnly, Category = "Arctic|Audio|Events")
    TObjectPtr<USoundBase> TreeSnowSheddingSound;

    UPROPERTY(VisibleAnywhere, Category = "Arctic|Audio")
    TObjectPtr<UAudioComponent> OpenWindLoop;

    UPROPERTY(VisibleAnywhere, Category = "Arctic|Audio")
    TObjectPtr<UAudioComponent> ForestWindLoop;

    UPROPERTY(VisibleAnywhere, Category = "Arctic|Audio")
    TObjectPtr<UAudioComponent> SnowfallAmbienceLoop;

    UPROPERTY(VisibleAnywhere, Category = "Arctic|Audio")
    TObjectPtr<UAudioComponent> FrozenLakeAmbienceLoop;

    FVector2D FrozenLakeCenter = FVector2D(-11500.0f, -13500.0f);
    float FrozenLakeAudioRadius = 15500.0f;
    float OpenWindCurrentVolume = 0.0f;
    float ForestWindCurrentVolume = 0.0f;
    float SnowfallCurrentVolume = 0.0f;
    float FrozenLakeCurrentVolume = 0.0f;
};
