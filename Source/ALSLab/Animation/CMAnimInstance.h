#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "ALSLab/Animation/AnimInstanceInterface.h"
#include "Animation/AnimExecutionContext.h"
#include "Animation/AnimNodeReference.h"
#include "ALSLab/Misc/Misc.h"
#include "CMAnimInstance.generated.h"

class ACMCharacter;
class UCMAnimLayers;

UCLASS()
class ALSLAB_API UCMAnimInstance : public UAnimInstance, public IAnimInstanceInterface {
    GENERATED_BODY()

   public:
    virtual void NativeInitializeAnimation() override;
    virtual void NativeUpdateAnimation(float DeltaSeconds) override;

    // ============================== IAnimInstanceInterface ==============================
   public:
    virtual void SetPosture(EPosture NewPosture) override { Posture = NewPosture; }
    virtual void SetGait(EGait NewGait) override { Gait = NewGait; }

   protected:
    UFUNCTION(BlueprintCallable, Meta = (BlueprintThreadSafe))
    void IdleOnUpdate(const FAnimUpdateContext& Context, const FAnimNodeReference& NodeReference);

    // ============================== Animation Sequence ==============================
   private:
    UAnimSequence* UnarmedIdleAnimSequence;
    UAnimSequence* PistolIdleAnimSequence;
    UAnimSequence* RifleIdleAnimSequence;

    // ============================== Reference ==============================
   protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ALSLab|Reference", Transient)
    TObjectPtr<ACMCharacter> Character;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|Reference", Transient)
    FVector Velocity;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|Reference", Transient)
    EPosture Posture = EPosture::EP_Unarmed;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|Reference", Transient)
    EGait Gait = EGait::EG_Jog;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|Reference", Transient)
    FRotator RotationPreviousFrame;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|Reference", Transient)
    FRotator Rotation;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|Reference", Transient)
    float LocomotionAngle;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|Reference", Transient)
    ECMDirection LocomotionDirection;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|Reference", Transient)
    FVector Acceleration;

    friend UCMAnimLayers;

    private:
    void UpdateLocomotionDirection();

    // ============================== Debug ==============================
    void Debug();
};
