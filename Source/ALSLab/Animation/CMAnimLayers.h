#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimExecutionContext.h"
#include "Animation/AnimNodeReference.h"
#include "CMAnimLayers.generated.h"

UCLASS()
class ALSLAB_API UCMAnimLayers : public UAnimInstance {
    GENERATED_BODY()

   public:
    UCMAnimLayers();

    UFUNCTION(BlueprintCallable, Meta = (BlueprintThreadSafe))
    void IdleOnUpdate(const FAnimUpdateContext& Context, const FAnimNodeReference& NodeReference);

   protected:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab", Transient)
    UAnimSequence* IdleAnimSequence;
};
