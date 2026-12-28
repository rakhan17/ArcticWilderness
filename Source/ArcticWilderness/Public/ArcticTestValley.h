#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ArcticTestValley.generated.h"

class UProceduralMeshComponent;
class UDirectionalLightComponent;
class USkyLightComponent;
class USkyAtmosphereComponent;
class UExponentialHeightFogComponent;
class APawn;

struct FArcticSnowDeposit
{
    FVector Center = FVector::ZeroVector;
    FVector WindDirection = FVector(1.0f, 0.0f, 0.0f);
    FVector CrossWind = FVector(0.0f, 1.0f, 0.0f);
    float Length = 420.0f;
    float Width = 240.0f;
    float DepthCm = 22.0f;
    float Shelter = 0.0f;
};

struct FArcticIceCrack
{
    TArray<FVector> Points;
    float Width = 5.0f;
};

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
    void UpdateIceCracks(float DeltaSeconds, const APawn* PlayerPawn, float AirTemperatureC);
    void AddIceCrack(const FVector& LocalStart, float IceThicknessCm);
    void RebuildIceCrackMesh();

    UFUNCTION(BlueprintImplementableEvent, Category = "Arctic|Ice")
    void OnIceCrackGenerated(float IceThicknessCm, FVector WorldLocation, float Stress);
    void BuildPineForest();
    void BuildSnowDrifts();
    void UpdateSnowAccumulation(float DeltaSeconds, const FVector& WindDirection, float WindSpeed, float GustIntensity, float SnowfallIntensity, float AirTemperatureC);
    void RebuildSnowDriftMesh();
    void UpdateFallingTreeSnow(float DeltaSeconds, const FVector& WindDirection, float WindSpeed, float GustIntensity);
    float SampleHeight(float X, float Y) const;

    UPROPERTY(VisibleAnywhere, Category = "Arctic|World")
    TObjectPtr<UProceduralMeshComponent> TerrainMesh;

    UPROPERTY(VisibleAnywhere, Category = "Arctic|World")
    TObjectPtr<UProceduralMeshComponent> LakeMesh;

    UPROPERTY(VisibleAnywhere, Category = "Arctic|Ice")
    TObjectPtr<UProceduralMeshComponent> IceCrackMesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Arctic|Ice", meta = (AllowPrivateAccess = "true"))
    float EstimatedIceThicknessCm = 62.0f;

    TArray<FArcticIceCrack> IceCracks;
    float IceStressAccumulator = 0.0f;
    float IceCrackCooldown = 0.0f;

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

    TArray<FArcticSnowDeposit> SnowDeposits;
    TArray<FVector> SnowDriftVertices;
    TArray<int32> SnowDriftTriangles;
    TArray<FVector> SnowDriftNormals;
    TArray<FVector2D> SnowDriftUVs;
    TArray<FLinearColor> SnowDriftColors;
    float SnowAccumulationTimer = 0.0f;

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
