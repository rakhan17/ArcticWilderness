#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "ArcticGameMode.generated.h"

class AArcticAudioEnvironment;\nclass AArcticMenuCabin;

/** Default gameplay mode for the first-person wilderness prototype. */
UCLASS()
class ARCTICWILDERNESS_API AArcticGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AArcticGameMode();

protected:
    virtual void StartPlay() override;

    /** Set this to a Blueprint child to assign authored loop and one-shot sounds. */
    UPROPERTY(EditDefaultsOnly, Category = "Arctic|Audio")
    TSubclassOf<AArcticAudioEnvironment> AudioEnvironmentClass;
};
