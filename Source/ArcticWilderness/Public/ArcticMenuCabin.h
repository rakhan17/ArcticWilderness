#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ArcticMenuCabin.generated.h"

class USceneComponent;
class UStaticMeshComponent;
class UPointLightComponent;

/** Lightweight procedural-feeling cabin set dressing for the live startup-menu backdrop. */
UCLASS()
class ARCTICWILDERNESS_API AArcticMenuCabin : public AActor
{
    GENERATED_BODY()

public:
    AArcticMenuCabin();

protected:
    virtual void Tick(float DeltaSeconds) override;

private:
    UPROPERTY()
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY()
    TArray<TObjectPtr<UStaticMeshComponent>> AnimatedTrees;

    UPROPERTY()
    TArray<TObjectPtr<UStaticMeshComponent>> SmokePuffs;

    UPROPERTY()
    TObjectPtr<USceneComponent> RockingChairPivot;

    UPROPERTY()
    TObjectPtr<UPointLightComponent> WindowLightA;

    UPROPERTY()
    TObjectPtr<UPointLightComponent> WindowLightB;

    float AnimationTime = 0.0f;
};
