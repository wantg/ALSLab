
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "ALSLab/Character/CharacterSpec.h"
#include "CMCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;

UCLASS()
class ALSLAB_API ACMCharacter : public ACharacter {
    GENERATED_BODY()

   public:
    ACMCharacter();

   protected:
    virtual void BeginPlay() override;

   public:
    virtual void Tick(float DeltaTime) override;

    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

   private:
    UPROPERTY(VisibleAnywhere, Category = "Camera")
    TObjectPtr<USpringArmComponent> SpringArm;

    UPROPERTY(VisibleAnywhere, Category = "Camera")
    TObjectPtr<UCameraComponent> Camera;

   public:
    EPosture GetPosture() { return Posture; }
    void SetPosture(EPosture NewPosture);

   protected:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab")
    EPosture Posture = EPosture::EP_Unarmed;
};
