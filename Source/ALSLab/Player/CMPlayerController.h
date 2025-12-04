#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "CMPlayerController.generated.h"

class ACMCharacter;
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;
class UGameplayAbility;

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
    TObjectPtr<UInputAction> MoveAction;

    UPROPERTY(EditDefaultsOnly, Category = "GASLab|Input|Movement")
    TObjectPtr<UInputAction> LookAction;

    UPROPERTY(EditDefaultsOnly, Category = "GASLab|Input|Movement")
    TObjectPtr<UInputAction> JumpAction;

    void Move(const FInputActionValue& Value);
    void Look(const FInputActionValue& Value);
    void Jump();
    void StopJumping();
};
