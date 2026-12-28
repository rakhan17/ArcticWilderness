#include "ArcticGameMode.h"
#include "ArcticPlayerCharacter.h"

AArcticGameMode::AArcticGameMode()
{
    DefaultPawnClass = AArcticPlayerCharacter::StaticClass();
}
