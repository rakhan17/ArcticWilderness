#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "ArcticGameMode.generated.h"

/** Default gameplay mode for the first-person wilderness prototype. */
UCLASS()
class ARCTICWILDERNESS_API AArcticGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AArcticGameMode();

protected:
    virtual void StartPlay() override;
};
