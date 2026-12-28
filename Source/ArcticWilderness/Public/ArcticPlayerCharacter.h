#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "ArcticPlayerCharacter.generated.h"

class UCameraComponent;

/**
 * Minimal first-person pawn foundation.
 * Camera and movement tuning will be exposed to project settings and UI later.
 */
UCLASS()
class ARCTICWILDERNESS_API AArcticPlayerCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AArcticPlayerCharacter();

    UCameraComponent* GetFirstPersonCamera() const { return FirstPersonCamera; }

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
    TObjectPtr<UCameraComponent> FirstPersonCamera;
};
