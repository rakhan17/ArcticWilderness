#include "ArcticGameMode.h"

#include "ArcticPlayerCharacter.h"
#include "ArcticTestValley.h"
#include "ArcticSnowfall.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerStart.h"

AArcticGameMode::AArcticGameMode()
{
    DefaultPawnClass = AArcticPlayerCharacter::StaticClass();
}

void AArcticGameMode::StartPlay()
{
    if (UWorld* World = GetWorld())
    {
        FActorSpawnParameters SpawnParams;
        SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

        World->SpawnActor<AArcticTestValley>(
            AArcticTestValley::StaticClass(),
            FVector::ZeroVector,
            FRotator::ZeroRotator,
            SpawnParams);

        World->SpawnActor<AArcticSnowfall>(
            AArcticSnowfall::StaticClass(),
            FVector::ZeroVector,
            FRotator::ZeroRotator,
            SpawnParams);

        bool bHasPlayerStart = false;
        for (TActorIterator<APlayerStart> It(World); It; ++It)
        {
            bHasPlayerStart = true;
            break;
        }

        if (!bHasPlayerStart)
        {
            World->SpawnActor<APlayerStart>(
                APlayerStart::StaticClass(),
                FVector(0.0f, 0.0f, 320.0f),
                FRotator(0.0f, 35.0f, 0.0f),
                SpawnParams);
        }
    }

    Super::StartPlay();
}
