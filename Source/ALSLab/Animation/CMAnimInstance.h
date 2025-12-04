#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "ALSLab/Animation/AnimInstanceInterface.h"
#include "CMAnimInstance.generated.h"

class ACMCharacter;

UCLASS()
class ALSLAB_API UCMAnimInstance : public UAnimInstance, public IAnimInstanceInterface {
    GENERATED_BODY()

   public:
    virtual void NativeInitializeAnimation() override;
    virtual void NativeThreadSafeUpdateAnimation(float DeltaSeconds) override;

    // ============================== IAnimInstanceInterface ==============================
   public:
    virtual void SetPosture(EPosture NewPosture) override { Posture = NewPosture; }

   protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ALSLab", Transient)
    TObjectPtr<ACMCharacter> Character;

    EPosture Posture = EPosture::EP_Unarmed;
};
