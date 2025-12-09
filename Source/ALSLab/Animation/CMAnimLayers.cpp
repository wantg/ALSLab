#include "ALSLab/Animation/CMAnimLayers.h"
#include "SequencePlayerLibrary.h"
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
}

void UCMAnimLayers::NativeInitializeAnimation() {
    Super::NativeInitializeAnimation();
    BaseAnimInstance = Cast<UCMAnimInstance>(GetOwningComponent()->GetAnimInstance());
}

void UCMAnimLayers::NativeUpdateAnimation(float DeltaSeconds) {
    Super::NativeUpdateAnimation(DeltaSeconds);
    if (!BaseAnimInstance) return;
    RotationYawFromPreviousFrame = FMath::Clamp((BaseAnimInstance->Rotation.Yaw - BaseAnimInstance->RotationPreviousFrame.Yaw) / DeltaSeconds, -90.0f, 90.0f);
    if (BaseAnimInstance->LocomotionDirection == ECMDirection::ED_Back) RotationYawFromPreviousFrame *= -1;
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
        switch (BaseAnimInstance->LocomotionDirection) {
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
        switch (BaseAnimInstance->LocomotionDirection) {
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
