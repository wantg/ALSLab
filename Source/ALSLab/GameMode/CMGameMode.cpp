#include "ALSLab/GameMode/CMGameMode.h"
#include "ALSLab/Character/CMCharacter.h"
#include "ALSLab/Player/CMPlayerController.h"

ACMGameMode::ACMGameMode() {
    DefaultPawnClass      = ACMCharacter::StaticClass();
    PlayerControllerClass = ACMPlayerController::StaticClass();
}
