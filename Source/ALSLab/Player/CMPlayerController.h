#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "CMPlayerController.generated.h"

class ACMCharacter;

UCLASS()
class ALSLAB_API ACMPlayerController : public APlayerController {
    GENERATED_BODY()

   protected:
    virtual void OnPossess(APawn* aPawn) override;
    virtual bool InputKey(const FInputKeyEventArgs& Params) override;

   private:
    ACMCharacter* Character;
};
