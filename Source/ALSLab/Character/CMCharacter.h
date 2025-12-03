
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "CMCharacter.generated.h"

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
};
