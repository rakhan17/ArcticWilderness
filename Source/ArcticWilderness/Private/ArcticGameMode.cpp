#include "ArcticGameMode.h"

#include "ArcticPlayerCharacter.h"
#include "ArcticTestValley.h"
#include "Engine/World.h"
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

        if (!World->GetAuthGameMode()->FindPlayerStart(nullptr))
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
