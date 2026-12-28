#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ArcticSnowTrail.generated.h"

class UProceduralMeshComponent;

/** A shallow displaced-snow trough with raised powder pushed to either side. */
UCLASS()
class ARCTICWILDERNESS_API AArcticSnowTrail : public AActor
{
    GENERATED_BODY()

public:
    AArcticSnowTrail();

protected:
    virtual void BeginPlay() override;

private:
    void BuildTrail();

    UPROPERTY(VisibleAnywhere, Category = "Arctic|Snow")
    TObjectPtr<UProceduralMeshComponent> TrailMesh;
};
