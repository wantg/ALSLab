#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimExecutionContext.h"
#include "Animation/AnimNodeReference.h"
#include "CMAnimLayers.generated.h"

class UCMAnimInstance;

UCLASS()
class ALSLAB_API UCMAnimLayers : public UAnimInstance {
    GENERATED_BODY()

   public:
    UCMAnimLayers();

   public:
    virtual void NativeInitializeAnimation() override;
    virtual void NativeUpdateAnimation(float DeltaSeconds) override;

   protected:
    UFUNCTION(BlueprintCallable, Meta = (BlueprintThreadSafe))
    void IdleOnUpdate(const FAnimUpdateContext& Context, const FAnimNodeReference& NodeReference);

    UFUNCTION(BlueprintCallable, Meta = (BlueprintThreadSafe))
    void MovementOnUpdate(const FAnimUpdateContext& Context, const FAnimNodeReference& NodeReference);

    // ============================== Animation Sequence ==============================
   protected:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Idle", Transient)
    UAnimSequence* IdleAnimSequence;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Walk", Transient)
    UAnimSequence* WalkForwardAnimSequence;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Walk", Transient)
    UAnimSequence* WalkBackAnimSequence;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Walk", Transient)
    UAnimSequence* WalkLeftAnimSequence;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Walk", Transient)
    UAnimSequence* WalkRightAnimSequence;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Jog", Transient)
    UAnimSequence* JogForwardAnimSequence;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Jog", Transient)
    UAnimSequence* JogBackAnimSequence;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Jog", Transient)
    UAnimSequence* JogLeftAnimSequence;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Jog", Transient)
    UAnimSequence* JogRightAnimSequence;

    // ============================== Reference ==============================
   protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ALSLab|Reference", Transient)
    UCMAnimInstance* BaseAnimInstance;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ALSLab|Reference", Transient)
    float RotationYawFromPreviousFrame;
};
