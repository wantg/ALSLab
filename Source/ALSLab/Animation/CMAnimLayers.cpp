#include "ALSLab/Animation/CMAnimLayers.h"
#include "SequencePlayerLibrary.h"
#include "SequenceEvaluatorLibrary.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "AnimCharacterMovementLibrary.h"
#include "AnimDistanceMatchingLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "ALSLab/Animation/CMAnimInstance.h"

UCMAnimLayers::UCMAnimLayers() {
    AS_Idle = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Idle/MM_Unarmed_Idle_Ready"));

    AS_WalkForward = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Cycle/Walk/MM_Unarmed_Walk_Fwd"));
    AS_WalkBack    = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Cycle/Walk/MM_Unarmed_Walk_Bwd"));
    AS_WalkLeft    = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Cycle/Walk/MM_Unarmed_Walk_Left"));
    AS_WalkRight   = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Cycle/Walk/MM_Unarmed_Walk_Right"));

    AS_JogForward = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Cycle/Jog/MM_Unarmed_Jog_Fwd"));
    AS_JogBack    = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Cycle/Jog/MM_Unarmed_Jog_Bwd"));
    AS_JogLeft    = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Cycle/Jog/MM_Unarmed_Jog_Left"));
    AS_JogRight   = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Cycle/Jog/MM_Unarmed_Jog_Right"));

    AS_WalkStopForward = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Stop/Walk/MM_Unarmed_Walk_Fwd_Stop"));
    AS_WalkStopBack    = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Stop/Walk/MM_Unarmed_Walk_Bwd_Stop"));
    AS_WalkStopLeft    = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Stop/Walk/MM_Unarmed_Walk_Left_Stop"));
    AS_WalkStopRight   = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Stop/Walk/MM_Unarmed_Walk_Right_Stop"));
    AS_JogStopForward  = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Stop/Jog/MM_Unarmed_Jog_Fwd_Stop"));
    AS_JogStopBack     = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Stop/Jog/MM_Unarmed_Jog_Bwd_Stop"));
    AS_JogStopLeft     = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Stop/Jog/MM_Unarmed_Jog_Left_Stop"));
    AS_JogStopRight    = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Stop/Jog/MM_Unarmed_Jog_Right_Stop"));

    AS_WalkStartForward = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Start/Walk/MM_Unarmed_Walk_Fwd_Start"));
    AS_WalkStartBack    = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Start/Walk/MM_Unarmed_Walk_Bwd_Start"));
    AS_WalkStartLeft    = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Start/Walk/MM_Unarmed_Walk_Left_Start"));
    AS_WalkStartRight   = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Start/Walk/MM_Unarmed_Walk_Right_Start"));
    AS_JogStartForward  = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Start/Jog/MM_Unarmed_Jog_Fwd_Start"));
    AS_JogStartBack     = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Start/Jog/MM_Unarmed_Jog_Bwd_Start"));
    AS_JogStartLeft     = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Start/Jog/MM_Unarmed_Jog_Left_Start"));
    AS_JogStartRight    = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Start/Jog/MM_Unarmed_Jog_Right_Start"));

    AS_WalkPivotForward = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Pivot/Walk/MM_Unarmed_Walk_Fwd_Pivot"));
    AS_WalkPivotBack    = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Pivot/Walk/MM_Unarmed_Walk_Bwd_Pivot"));
    AS_WalkPivotLeft    = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Pivot/Walk/MM_Unarmed_Walk_Left_Pivot"));
    AS_WalkPivotRight   = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Pivot/Walk/MM_Unarmed_Walk_Right_Pivot"));
    AS_JogPivotForward  = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Pivot/Jog/MM_Unarmed_Jog_Fwd_Pivot"));
    AS_JogPivotBack     = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Pivot/Jog/MM_Unarmed_Jog_Bwd_Pivot"));
    AS_JogPivotLeft     = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Pivot/Jog/MM_Unarmed_Jog_Left_Pivot"));
    AS_JogPivotRight    = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Pivot/Jog/MM_Unarmed_Jog_Right_Pivot"));
}

void UCMAnimLayers::NativeInitializeAnimation() {
    Super::NativeInitializeAnimation();
    BaseAnimInstance = Cast<UCMAnimInstance>(GetOwningComponent()->GetAnimInstance());
}

void UCMAnimLayers::NativeUpdateAnimation(float DeltaSeconds) {
    Super::NativeUpdateAnimation(DeltaSeconds);
    if (!BaseAnimInstance) return;
    RotationYawFromPreviousFrame = FMath::Clamp((BaseAnimInstance->Rotation.Yaw - BaseAnimInstance->RotationPreviousFrame.Yaw) / DeltaSeconds, -90.0f, 90.0f);
    if (BaseAnimInstance->VelocityDirection == ECMDirection::ED_Back) RotationYawFromPreviousFrame *= -1;
}

void UCMAnimLayers::IdleOnUpdate(const FAnimUpdateContext& Context, const FAnimNodeReference& NodeReference) {
    FSequencePlayerReference SequencePlayer;
    bool Result;
    USequencePlayerLibrary::ConvertToSequencePlayerPure(NodeReference, SequencePlayer, Result);
    USequencePlayerLibrary::SetSequenceWithInertialBlending(Context, SequencePlayer, AS_Idle, 0.2f);
}

void UCMAnimLayers::MovementOnUpdate(const FAnimUpdateContext& Context, const FAnimNodeReference& NodeReference) {
    UAnimSequenceBase* Sequence = nullptr;
    switch (BaseAnimInstance->Gait) {
    case EGait::EG_Walk:
        switch (BaseAnimInstance->VelocityDirection) {
        case ECMDirection::ED_Forward:
            Sequence = AS_WalkForward;
            break;
        case ECMDirection::ED_Back:
            Sequence = AS_WalkBack;
            break;
        case ECMDirection::ED_Left:
            Sequence = AS_WalkLeft;
            break;
        case ECMDirection::ED_Right:
            Sequence = AS_WalkRight;
            break;
        }
        break;
    case EGait::EG_Jog:
        switch (BaseAnimInstance->VelocityDirection) {
        case ECMDirection::ED_Forward:
            Sequence = AS_JogForward;
            break;
        case ECMDirection::ED_Back:
            Sequence = AS_JogBack;
            break;
        case ECMDirection::ED_Left:
            Sequence = AS_JogLeft;
            break;
        case ECMDirection::ED_Right:
            Sequence = AS_JogRight;
            break;
        }
        break;
    default:
        return;
    }
    EAnimNodeReferenceConversionResult ConversionResult;
    FSequencePlayerReference SequencePlayer = USequencePlayerLibrary::ConvertToSequencePlayer(NodeReference, ConversionResult);
    USequencePlayerLibrary::SetSequenceWithInertialBlending(Context, SequencePlayer, Sequence, 0.2f);
}

void UCMAnimLayers::StopOnBecomeRelevant(const FAnimUpdateContext& Context, const FAnimNodeReference& NodeReference) {
    UAnimSequenceBase* Sequence = nullptr;
    switch (BaseAnimInstance->Gait) {
    case EGait::EG_Walk:
        switch (BaseAnimInstance->VelocityDirection) {
        case ECMDirection::ED_Forward:
            Sequence = AS_WalkStopForward;
            break;
        case ECMDirection::ED_Back:
            Sequence = AS_WalkStopBack;
            break;
        case ECMDirection::ED_Left:
            Sequence = AS_WalkStopLeft;
            break;
        case ECMDirection::ED_Right:
            Sequence = AS_WalkStopRight;
            break;
        }
        break;
    case EGait::EG_Jog:
        switch (BaseAnimInstance->VelocityDirection) {
        case ECMDirection::ED_Forward:
            Sequence = AS_JogStopForward;
            break;
        case ECMDirection::ED_Back:
            Sequence = AS_JogStopBack;
            break;
        case ECMDirection::ED_Left:
            Sequence = AS_JogStopLeft;
            break;
        case ECMDirection::ED_Right:
            Sequence = AS_JogStopRight;
            break;
        }
        break;
    default:
        return;
    }
    EAnimNodeReferenceConversionResult ConversionResult;
    FSequenceEvaluatorReference SequenceEvaluator = USequenceEvaluatorLibrary::ConvertToSequenceEvaluator(NodeReference, ConversionResult);
    USequenceEvaluatorLibrary::SetSequenceWithInertialBlending(Context, SequenceEvaluator, Sequence, 0.2f);
    USequenceEvaluatorLibrary::SetExplicitTime(SequenceEvaluator, 0.0f);
}

void UCMAnimLayers::StopOnUpdate(const FAnimUpdateContext& Context, const FAnimNodeReference& NodeReference) {
    EAnimNodeReferenceConversionResult ConversionResult;
    FSequenceEvaluatorReference SequenceEvaluator = USequenceEvaluatorLibrary::ConvertToSequenceEvaluator(NodeReference, ConversionResult);

    UCharacterMovementComponent* CMC = Cast<ACharacter>(BaseAnimInstance->GetOwningActor())->GetCharacterMovement();
    FVector PredictStopLocation      = UAnimCharacterMovementLibrary::PredictGroundMovementStopLocation(BaseAnimInstance->Velocity, CMC->bUseSeparateBrakingFriction, CMC->BrakingFriction, CMC->GroundFriction, CMC->BrakingFrictionFactor, CMC->BrakingDecelerationWalking);
    float PredictStopDistance        = PredictStopLocation.Size2D();
    if (PredictStopDistance > 0.0f) {
        UAnimDistanceMatchingLibrary::DistanceMatchToTarget(SequenceEvaluator, PredictStopDistance, "Distance");
        return;
    }

    USequenceEvaluatorLibrary::AdvanceTime(Context, SequenceEvaluator, 1.0f);
}

void UCMAnimLayers::StartOnBecomeRelevant(const FAnimUpdateContext& Context, const FAnimNodeReference& NodeReference) {
    UAnimSequenceBase* Sequence = nullptr;
    switch (BaseAnimInstance->Gait) {
    case EGait::EG_Walk:
        switch (BaseAnimInstance->VelocityDirection) {
        case ECMDirection::ED_Forward:
            Sequence = AS_WalkStartForward;
            break;
        case ECMDirection::ED_Back:
            Sequence = AS_WalkStartBack;
            break;
        case ECMDirection::ED_Left:
            Sequence = AS_WalkStartLeft;
            break;
        case ECMDirection::ED_Right:
            Sequence = AS_WalkStartRight;
            break;
        }
        break;
    case EGait::EG_Jog:
        switch (BaseAnimInstance->VelocityDirection) {
        case ECMDirection::ED_Forward:
            Sequence = AS_JogStartForward;
            break;
        case ECMDirection::ED_Back:
            Sequence = AS_JogStartBack;
            break;
        case ECMDirection::ED_Left:
            Sequence = AS_JogStartLeft;
            break;
        case ECMDirection::ED_Right:
            Sequence = AS_JogStartRight;
            break;
        }
        break;
    default:
        return;
    }
    EAnimNodeReferenceConversionResult ConversionResult;
    FSequenceEvaluatorReference SequenceEvaluator = USequenceEvaluatorLibrary::ConvertToSequenceEvaluator(NodeReference, ConversionResult);
    USequenceEvaluatorLibrary::SetSequenceWithInertialBlending(Context, SequenceEvaluator, Sequence, 0.2f);
    USequenceEvaluatorLibrary::SetExplicitTime(SequenceEvaluator, 0.0f);
}

void UCMAnimLayers::StartOnUpdate(const FAnimUpdateContext& Context, const FAnimNodeReference& NodeReference) {
    EAnimNodeReferenceConversionResult ConversionResult;
    FSequenceEvaluatorReference SequenceEvaluator = USequenceEvaluatorLibrary::ConvertToSequenceEvaluator(NodeReference, ConversionResult);

    float DistanceTraveled = (BaseAnimInstance->Location, BaseAnimInstance->LocationPreviousFrame).Size2D();
    UAnimDistanceMatchingLibrary::AdvanceTimeByDistanceMatching(Context, SequenceEvaluator, DistanceTraveled, "Distance");
}

UAnimSequenceBase* UCMAnimLayers::GetPivotAnimSequence() {
    switch (BaseAnimInstance->Gait) {
    case EGait::EG_Walk:
        switch (BaseAnimInstance->AccelerationDirection) {
        case ECMDirection::ED_Forward:
            return AS_WalkPivotBack;
            break;
        case ECMDirection::ED_Back:
            return AS_WalkPivotForward;
            break;
        case ECMDirection::ED_Left:
            return AS_WalkPivotRight;
            break;
        case ECMDirection::ED_Right:
            return AS_WalkPivotLeft;
            break;
        }
        break;
    case EGait::EG_Jog:
        switch (BaseAnimInstance->AccelerationDirection) {
        case ECMDirection::ED_Forward:
            return AS_JogPivotBack;
            break;
        case ECMDirection::ED_Back:
            return AS_JogPivotForward;
            break;
        case ECMDirection::ED_Left:
            return AS_JogPivotRight;
            break;
        case ECMDirection::ED_Right:
            return AS_JogPivotLeft;
            break;
        }
        break;
    default:
        return nullptr;
    }
    return nullptr;
}

void UCMAnimLayers::PivotStateOnBecomeRelevant(const FAnimUpdateContext& Context, const FAnimNodeReference& NodeReference) {
    UAnimSequenceBase* Sequence = GetPivotAnimSequence();
    if (!IsValid(Sequence)) return;

    BaseAnimInstance->StartPivot();
    // 用动画通知更准确
    UKismetSystemLibrary::RetriggerableDelay(this, Sequence->GetPlayLength() - 1.1f, FLatentActionInfo{1, 1, TEXT("EndPivot"), BaseAnimInstance});

    EAnimNodeReferenceConversionResult ConversionResult;
    FSequenceEvaluatorReference SequenceEvaluator = USequenceEvaluatorLibrary::ConvertToSequenceEvaluator(NodeReference, ConversionResult);
    USequenceEvaluatorLibrary::SetSequenceWithInertialBlending(Context, SequenceEvaluator, Sequence, 0.2f);
    USequenceEvaluatorLibrary::SetExplicitTime(SequenceEvaluator, 0.0f);
}

void UCMAnimLayers::PivotStateOnUpdate(const FAnimUpdateContext& Context, const FAnimNodeReference& NodeReference) {
    UAnimSequenceBase* Sequence = GetPivotAnimSequence();
    if (!IsValid(Sequence)) return;

    EAnimNodeReferenceConversionResult ConversionResult;
    FSequenceEvaluatorReference SequenceEvaluator = USequenceEvaluatorLibrary::ConvertToSequenceEvaluator(NodeReference, ConversionResult);

    if (FVector::DotProduct(BaseAnimInstance->Velocity.GetSafeNormal2D(0.0001f), BaseAnimInstance->Acceleration.GetSafeNormal2D(0.0001f)) < 0.0f) {
        // stop
        if (USequenceEvaluatorLibrary::GetSequence(SequenceEvaluator) != Sequence) {
            USequenceEvaluatorLibrary::SetSequenceWithInertialBlending(Context, SequenceEvaluator, Sequence, 0.2f);
        }
        UCharacterMovementComponent* CMC = Cast<ACharacter>(BaseAnimInstance->GetOwningActor())->GetCharacterMovement();
        FVector PredictPivotLocation     = UAnimCharacterMovementLibrary::PredictGroundMovementPivotLocation(BaseAnimInstance->Acceleration, BaseAnimInstance->Velocity, CMC->GroundFriction);
        UAnimDistanceMatchingLibrary::DistanceMatchToTarget(SequenceEvaluator, PredictPivotLocation.Size2D(), "Distance");
    } else {
        // start
        float DistanceTraveled = (BaseAnimInstance->Location, BaseAnimInstance->LocationPreviousFrame).Size2D();
        UAnimDistanceMatchingLibrary::AdvanceTimeByDistanceMatching(Context, SequenceEvaluator, DistanceTraveled, "Distance");
    }
}
