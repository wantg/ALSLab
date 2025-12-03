#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "CMAnimInstance.generated.h"

class ACMCharacter;

UCLASS()
class ALSLAB_API UCMAnimInstance : public UAnimInstance {
    GENERATED_BODY()

   public:
    virtual void NativeInitializeAnimation() override;
    virtual void NativeUpdateAnimation(float DeltaTime) override;

   protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ALSLab", Transient)
    TObjectPtr<ACMCharacter> Character;
};
