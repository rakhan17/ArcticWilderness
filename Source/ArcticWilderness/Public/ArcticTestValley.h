#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ArcticTestValley.generated.h"

class UProceduralMeshComponent;
class UDirectionalLightComponent;
class USkyLightComponent;
class USkyAtmosphereComponent;
class UExponentialHeightFogComponent;

/**
 * Runtime-generated greybox environment for the first playable world milestone.
 * Geometry is deliberately lightweight and is intended to be replaced by authored
 * landscape/material assets as the art pipeline comes online.
 */
UCLASS()
class ARCTICWILDERNESS_API AArcticTestValley : public AActor
{
    GENERATED_BODY()

public:
    AArcticTestValley();

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

private:
    void BuildTerrain();
    void BuildFrozenLake();
    void BuildPineForest();
    void BuildSnowDrifts();
    void UpdateFallingTreeSnow(float DeltaSeconds, const FVector& WindDirection, float WindSpeed, float GustIntensity);
    float SampleHeight(float X, float Y) const;

    UPROPERTY(VisibleAnywhere, Category = "Arctic|World")
    TObjectPtr<UProceduralMeshComponent> TerrainMesh;

    UPROPERTY(VisibleAnywhere, Category = "Arctic|World")
    TObjectPtr<UProceduralMeshComponent> LakeMesh;

    UPROPERTY(Transient, Category = "Arctic|Vegetation")
    TArray<TObjectPtr<UProceduralMeshComponent>> WindTrees;

    UPROPERTY(Transient, Category = "Arctic|Vegetation")
    TArray<float> TreeSwayPhases;

    UPROPERTY(Transient, Category = "Arctic|Vegetation")
    TArray<float> TreeSwayResponses;

    UPROPERTY(VisibleAnywhere, Category = "Arctic|Snow")
    TObjectPtr<UProceduralMeshComponent> SnowDriftMesh;

    UPROPERTY(VisibleAnywhere, Category = "Arctic|Snow")
    TObjectPtr<UProceduralMeshComponent> FallingTreeSnowMesh;

    UPROPERTY(Transient, Category = "Arctic|Snow")
    TArray<FVector> FallingSnowPositions;

    UPROPERTY(Transient, Category = "Arctic|Snow")
    TArray<FVector> FallingSnowVelocities;

    UPROPERTY(Transient, Category = "Arctic|Snow")
    TArray<float> FallingSnowLifetimes;

    UPROPERTY(Transient, Category = "Arctic|Vegetation")
    TArray<float> TreeHeights;

    float SnowSheddingCooldown = 0.0f;

    UPROPERTY(VisibleAnywhere, Category = "Arctic|Atmosphere")
    TObjectPtr<UDirectionalLightComponent> SunLight;

    UPROPERTY(VisibleAnywhere, Category = "Arctic|Atmosphere")
    TObjectPtr<USkyLightComponent> SkyLight;

    UPROPERTY(VisibleAnywhere, Category = "Arctic|Atmosphere")
    TObjectPtr<USkyAtmosphereComponent> SkyAtmosphere;

    UPROPERTY(VisibleAnywhere, Category = "Arctic|Atmosphere")
    TObjectPtr<UExponentialHeightFogComponent> HeightFog;
};
