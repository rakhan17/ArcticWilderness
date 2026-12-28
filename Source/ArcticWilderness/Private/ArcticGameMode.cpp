#include "ArcticGameMode.h"

#include "ArcticPlayerCharacter.h"
#include "ArcticTestValley.h"
#include "ArcticSnowfall.h"
#include "ArcticWeatherZone.h"
#include "ArcticAudioEnvironment.h"\n#include "ArcticMenuCabin.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerStart.h"

AArcticGameMode::AArcticGameMode()
{
    DefaultPawnClass = AArcticPlayerCharacter::StaticClass();
    AudioEnvironmentClass = AArcticAudioEnvironment::StaticClass();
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

        // Place the menu cabin along the player's initial view direction.
        World->SpawnActor<AArcticMenuCabin>(
            AArcticMenuCabin::StaticClass(),
            FVector(1450.0f, 1015.0f, 260.0f),
            FRotator(0.0f, 215.0f, 0.0f),
            SpawnParams);

        World->SpawnActor<AArcticSnowfall>(
            AArcticSnowfall::StaticClass(),
            FVector::ZeroVector,
            FRotator::ZeroRotator,
            SpawnParams);

        const TSubclassOf<AArcticAudioEnvironment> AudioClass = AudioEnvironmentClass
            ? AudioEnvironmentClass
            : AArcticAudioEnvironment::StaticClass();
        World->SpawnActor<AArcticAudioEnvironment>(
            AudioClass,
            FVector::ZeroVector,
            FRotator::ZeroRotator,
            SpawnParams);

        if (AArcticWeatherZone* BlizzardZone = World->SpawnActor<AArcticWeatherZone>(
            AArcticWeatherZone::StaticClass(), FVector(24500.0f, 26500.0f, 500.0f),
            FRotator::ZeroRotator, SpawnParams))
        {
            BlizzardZone->ConfigureZone(EArcticWeatherPreset::Blizzard, 20);
        }

        if (AArcticWeatherZone* ClearPocket = World->SpawnActor<AArcticWeatherZone>(
            AArcticWeatherZone::StaticClass(), FVector(-18000.0f, -12000.0f, 300.0f),
            FRotator::ZeroRotator, SpawnParams))
        {
            ClearPocket->ConfigureZone(EArcticWeatherPreset::Clear, 10);
        }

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
