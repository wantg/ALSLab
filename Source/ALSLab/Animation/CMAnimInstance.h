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
    virtual void SetGait(EGait NewDesiredGait) override { DesiredGait = NewDesiredGait; }

   protected:
    UFUNCTION(BlueprintCallable, Meta = (BlueprintThreadSafe))
    void IdleOnUpdate(const FAnimUpdateContext& Context, const FAnimNodeReference& NodeReference);

    UFUNCTION(BlueprintCallable, Meta = (BlueprintThreadSafe))
    void PivotStateOnBecomeRelevant(const FAnimUpdateContext& Context, const FAnimNodeReference& NodeReference);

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
    EPosture Posture = EPosture::EP_Unarmed;

    // Velocity
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|Reference|Velocity", Transient)
    FVector Velocity;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|Reference|Velocity", Transient)
    float VelocityAngle;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|Reference|Velocity", Transient)
    ECMDirection VelocityDirection;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|Reference|Velocity", Transient)
    ECMDirection VelocityDirectionPreviousFrame;

    // Gait
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|Reference|Gait", Transient)
    EGait DesiredGait;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|Reference|Gait", Transient)
    EGait Gait = EGait::EG_Jog;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|Reference|Gait", Transient)
    EGait GaitPreviousFrame;

    // Location
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|Reference|Location", Transient)
    FVector Location;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|Reference|Location", Transient)
    FVector LocationPreviousFrame;

    // Rotation
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|Reference|Rotation", Transient)
    FRotator Rotation;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|Reference|Rotation", Transient)
    FRotator RotationPreviousFrame;

    // Acceleration
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|Reference|Acceleration", Transient)
    FVector Acceleration;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|Reference|Acceleration", Transient)
    FVector AccelerationOnStartPivot;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|Reference|Acceleration", Transient)
    float AccelerationAngle;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|Reference|Acceleration", Transient)
    ECMDirection AccelerationDirection;

    // Pivot
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|Reference|Acceleration", Transient)
    bool PivotOnPlaying;

    UFUNCTION()
    void StartPivot() { PivotOnPlaying = true; }

    UFUNCTION()
    void EndPivot() { PivotOnPlaying = false; }

    friend UCMAnimLayers;

   private:
    ECMDirection CalculateDirection(ECMDirection CurrentDirection, float Angle);

    // ============================== Debug ==============================
    void Debug();
};
