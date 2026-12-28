#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ArcticFootprint.generated.h"

class UProceduralMeshComponent;

/** Lightweight, non-colliding snow impression left by a walking player. */
UCLASS()
class ARCTICWILDERNESS_API AArcticFootprint : public AActor
{
    GENERATED_BODY()

public:
    AArcticFootprint();

protected:
    virtual void BeginPlay() override;

private:
    void BuildImprint();

    UPROPERTY(VisibleAnywhere, Category = "Arctic|Snow")
    TObjectPtr<UProceduralMeshComponent> ImprintMesh;
};
