#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "ALSLab/Character/CharacterSpec.h"
#include "AnimInstanceInterface.generated.h"

UINTERFACE(MinimalAPI, NotBlueprintable)
class UAnimInstanceInterface : public UInterface {
    GENERATED_BODY()
};

class ALSLAB_API IAnimInstanceInterface {
    GENERATED_BODY()

   public:
    UFUNCTION(BlueprintCallable)
    virtual void SetPosture(EPosture Posture) = 0;

    UFUNCTION(BlueprintCallable)
    virtual void SetGait(EGait Gait) = 0;
};
