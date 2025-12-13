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

    UFUNCTION(BlueprintCallable, Meta = (BlueprintThreadSafe))
    void StopOnBecomeRelevant(const FAnimUpdateContext& Context, const FAnimNodeReference& NodeReference);

    UFUNCTION(BlueprintCallable, Meta = (BlueprintThreadSafe))
    void StopOnUpdate(const FAnimUpdateContext& Context, const FAnimNodeReference& NodeReference);

    UFUNCTION(BlueprintCallable, Meta = (BlueprintThreadSafe))
    void StartOnBecomeRelevant(const FAnimUpdateContext& Context, const FAnimNodeReference& NodeReference);

    UFUNCTION(BlueprintCallable, Meta = (BlueprintThreadSafe))
    void StartOnUpdate(const FAnimUpdateContext& Context, const FAnimNodeReference& NodeReference);

    UFUNCTION(BlueprintCallable, Meta = (BlueprintThreadSafe))
    void PivotStateOnBecomeRelevant(const FAnimUpdateContext& Context, const FAnimNodeReference& NodeReference);

    UFUNCTION(BlueprintCallable, Meta = (BlueprintThreadSafe))
    void PivotStateOnUpdate(const FAnimUpdateContext& Context, const FAnimNodeReference& NodeReference);

    UAnimSequenceBase* GetPivotAnimSequence();

    // ============================== Animation Sequence ==============================
   protected:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Idle", Transient)
    TObjectPtr<UAnimSequence> AS_Idle;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Walk", Transient)
    TObjectPtr<UAnimSequence> AS_WalkForward;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Walk", Transient)
    TObjectPtr<UAnimSequence> AS_WalkBack;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Walk", Transient)
    TObjectPtr<UAnimSequence> AS_WalkLeft;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Walk", Transient)
    TObjectPtr<UAnimSequence> AS_WalkRight;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Jog", Transient)
    TObjectPtr<UAnimSequence> AS_JogForward;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Jog", Transient)
    TObjectPtr<UAnimSequence> AS_JogBack;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Jog", Transient)
    TObjectPtr<UAnimSequence> AS_JogLeft;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Jog", Transient)
    TObjectPtr<UAnimSequence> AS_JogRight;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Stop|Walk", Transient)
    TObjectPtr<UAnimSequence> AS_WalkStopForward;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Stop|Walk", Transient)
    TObjectPtr<UAnimSequence> AS_WalkStopBack;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Stop|Walk", Transient)
    TObjectPtr<UAnimSequence> AS_WalkStopLeft;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Stop|Walk", Transient)
    TObjectPtr<UAnimSequence> AS_WalkStopRight;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Stop|Jog", Transient)
    TObjectPtr<UAnimSequence> AS_JogStopForward;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Stop|Jog", Transient)
    TObjectPtr<UAnimSequence> AS_JogStopBack;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Stop|Jog", Transient)
    TObjectPtr<UAnimSequence> AS_JogStopLeft;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Stop|Jog", Transient)
    TObjectPtr<UAnimSequence> AS_JogStopRight;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Start|Walk", Transient)
    TObjectPtr<UAnimSequence> AS_WalkStartForward;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Start|Walk", Transient)
    TObjectPtr<UAnimSequence> AS_WalkStartBack;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Start|Walk", Transient)
    TObjectPtr<UAnimSequence> AS_WalkStartLeft;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Start|Walk", Transient)
    TObjectPtr<UAnimSequence> AS_WalkStartRight;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Start|Jog", Transient)
    TObjectPtr<UAnimSequence> AS_JogStartForward;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Start|Jog", Transient)
    TObjectPtr<UAnimSequence> AS_JogStartBack;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Start|Jog", Transient)
    TObjectPtr<UAnimSequence> AS_JogStartLeft;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Start|Jog", Transient)
    TObjectPtr<UAnimSequence> AS_JogStartRight;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Pivot|Walk", Transient)
    TObjectPtr<UAnimSequence> AS_WalkPivotForward;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Pivot|Walk", Transient)
    TObjectPtr<UAnimSequence> AS_WalkPivotBack;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Pivot|Walk", Transient)
    TObjectPtr<UAnimSequence> AS_WalkPivotLeft;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Pivot|Walk", Transient)
    TObjectPtr<UAnimSequence> AS_WalkPivotRight;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Pivot|Jog", Transient)
    TObjectPtr<UAnimSequence> AS_JogPivotForward;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Pivot|Jog", Transient)
    TObjectPtr<UAnimSequence> AS_JogPivotBack;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Pivot|Jog", Transient)
    TObjectPtr<UAnimSequence> AS_JogPivotLeft;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ALSLab|AnimSequence|Pivot|Jog", Transient)
    TObjectPtr<UAnimSequence> AS_JogPivotRight;

    // ============================== Reference ==============================
   protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ALSLab|Reference", Transient)
    TObjectPtr<UCMAnimInstance> BaseAnimInstance;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ALSLab|Reference", Transient)
    float RotationYawFromPreviousFrame;
};
