#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ArcticSnowfall.generated.h"

class UProceduralMeshComponent;

/** Lightweight camera-facing snow streak field. No per-flake physics or collision. */
UCLASS()
class ARCTICWILDERNESS_API AArcticSnowfall : public AActor
{
    GENERATED_BODY()

public:
    AArcticSnowfall();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaSeconds) override;

private:
    struct FSnowParticle
    {
        FVector Position = FVector::ZeroVector;
        float Length = 16.0f;
        float Width = 1.8f;
        float FallSpeed = 520.0f;
    };

    void ResetParticle(FSnowParticle& Particle, bool bRandomHeight);
    void RebuildSnowMesh(const FVector& CameraRight, const FVector& CameraForward, float ShelterFactor, float SnowfallIntensity);

    UPROPERTY(VisibleAnywhere, Category = "Arctic|Weather")
    TObjectPtr<UProceduralMeshComponent> SnowMesh;

    TArray<FSnowParticle> Particles;
    bool bMeshCreated = false;

    static constexpr int32 ParticleCount = 420;
    static constexpr float FieldHalfWidth = 5200.0f;
    static constexpr float FieldHeight = 3600.0f;
};
