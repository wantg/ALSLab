#include "ALSLab/Player/CMPlayerController.h"
#include "ALSLab/Character/CMCharacter.h"

bool ACMPlayerController::InputKey(const FInputKeyEventArgs& Params) {
    if (Params.Key == EKeys::One && Params.Event == EInputEvent::IE_Released) {
        Character->SetPosture(EPosture::EP_Unarmed);
    } else if (Params.Key == EKeys::Two && Params.Event == EInputEvent::IE_Released) {
        Character->SetPosture(EPosture::EP_Pistol);
    } else if (Params.Key == EKeys::Three && Params.Event == EInputEvent::IE_Released) {
        Character->SetPosture(EPosture::EP_Rifle);
    }

    return Super::InputKey(Params);
}

void ACMPlayerController::OnPossess(APawn* aPawn) {
    Super::OnPossess(aPawn);
    Character = Cast<ACMCharacter>(aPawn);
}
