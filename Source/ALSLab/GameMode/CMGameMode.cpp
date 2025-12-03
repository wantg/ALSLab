#include "ALSLab/GameMode/CMGameMode.h"
#include "ALSLab/Character/CMCharacter.h"

ACMGameMode::ACMGameMode() {
    DefaultPawnClass = ACMCharacter::StaticClass();
}
