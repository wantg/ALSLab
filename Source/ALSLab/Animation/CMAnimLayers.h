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

   protected:
    UFUNCTION(BlueprintCallable, Meta = (BlueprintThreadSafe))
    void IdleOnUpdate(const FAnimUpdateContext& Context, const FAnimNodeReference& NodeReference);

    UFUNCTION(BlueprintCallable, Meta = (BlueprintThreadSafe))
    void MovementOnUpdate(const FAnimUpdateContext& Context, const FAnimNodeReference& NodeReference);

    // ============================== Animation Sequence ==============================
   protected:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab", Transient)
    UAnimSequence* IdleAnimSequence;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab", Transient)
    UAnimSequence* WalkAnimSequence;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab", Transient)
    UAnimSequence* JogAnimSequence;

    // ============================== Reference ==============================
   protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ALSLab|Reference", Transient)
    UCMAnimInstance* BaseAnimInstance;
};
