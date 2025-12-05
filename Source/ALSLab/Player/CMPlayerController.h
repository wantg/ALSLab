#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "CMPlayerController.generated.h"

class ACMCharacter;
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;
struct FInputActionInstance;

UCLASS()
class ALSLAB_API ACMPlayerController : public APlayerController {
    GENERATED_BODY()

   public:
    ACMPlayerController();

   protected:
    virtual void OnPossess(APawn* aPawn) override;
    virtual void SetupInputComponent() override;
    virtual bool InputKey(const FInputKeyEventArgs& Params) override;

   private:
    ACMCharacter* Character;

   protected:
    UPROPERTY(EditDefaultsOnly, Category = "GASLab|Input")
    TArray<TObjectPtr<UInputMappingContext>> InputMappingContexts;

    UPROPERTY(EditDefaultsOnly, Category = "GASLab|Input|Movement")
    TObjectPtr<UInputAction> IA_Move;

    UPROPERTY(EditDefaultsOnly, Category = "GASLab|Input|Movement")
    TObjectPtr<UInputAction> IA_Look;

    UPROPERTY(EditDefaultsOnly, Category = "GASLab|Input|Movement")
    TObjectPtr<UInputAction> IA_Jump;

    UPROPERTY(EditDefaultsOnly, Category = "GASLab|Input|Movement")
    TObjectPtr<UInputAction> IA_Aim;

    void IA_Move_Handle(const FInputActionValue& Value);
    void IA_Look_Handle(const FInputActionValue& Value);
    void IA_Jump_Handle(const FInputActionInstance& ActionInstance);
    void IA_Aim_Handle(const FInputActionInstance& ActionInstance);
};
