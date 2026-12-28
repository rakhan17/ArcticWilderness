#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ArcticTestValley.generated.h"

class UProceduralMeshComponent;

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

private:
    void BuildTerrain();
    void BuildFrozenLake();
    void BuildPineForest();
    float SampleHeight(float X, float Y) const;

    UPROPERTY(VisibleAnywhere, Category = "Arctic|World")
    TObjectPtr<UProceduralMeshComponent> TerrainMesh;

    UPROPERTY(VisibleAnywhere, Category = "Arctic|World")
    TObjectPtr<UProceduralMeshComponent> LakeMesh;

    UPROPERTY(VisibleAnywhere, Category = "Arctic|World")
    TObjectPtr<UProceduralMeshComponent> ForestMesh;
};
