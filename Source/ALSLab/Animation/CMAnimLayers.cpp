#include "ALSLab/Animation/CMAnimLayers.h"
#include "SequencePlayerLibrary.h"
#include "ALSLab/Animation/CMAnimInstance.h"

UCMAnimLayers::UCMAnimLayers() {
    IdleAnimSequence        = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Idle/MM_Unarmed_Idle_Ready"));
    WalkForwardAnimSequence = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Cycle/Walk/MM_Unarmed_Walk_Fwd"));
    WalkBackAnimSequence    = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Cycle/Walk/MM_Unarmed_Walk_Bwd"));
    WalkLeftAnimSequence    = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Cycle/Walk/MM_Unarmed_Walk_Left"));
    WalkRightAnimSequence   = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Cycle/Walk/MM_Unarmed_Walk_Right"));
    JogForwardAnimSequence  = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Cycle/Jog/MM_Unarmed_Jog_Fwd"));
    JogBackAnimSequence     = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Cycle/Jog/MM_Unarmed_Jog_Bwd"));
    JogLeftAnimSequence     = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Cycle/Jog/MM_Unarmed_Jog_Left"));
    JogRightAnimSequence    = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Cycle/Jog/MM_Unarmed_Jog_Right"));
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
    USequencePlayerLibrary::SetSequenceWithInertialBlending(Context, SequencePlayer, IdleAnimSequence, 0.2f);
}

void UCMAnimLayers::MovementOnUpdate(const FAnimUpdateContext& Context, const FAnimNodeReference& NodeReference) {
    UAnimSequenceBase* Sequence = nullptr;
    switch (BaseAnimInstance->Gait) {
    case EGait::EG_Walk:
        switch (BaseAnimInstance->LocomotionDirection) {
        case ECMDirection::ED_Forward:
            Sequence = WalkForwardAnimSequence;
            break;
        case ECMDirection::ED_Back:
            Sequence = WalkBackAnimSequence;
            break;
        case ECMDirection::ED_Left:
            Sequence = WalkLeftAnimSequence;
            break;
        case ECMDirection::ED_Right:
            Sequence = WalkRightAnimSequence;
            break;
        }
        break;
    case EGait::EG_Jog:
        switch (BaseAnimInstance->LocomotionDirection) {
        case ECMDirection::ED_Forward:
            Sequence = JogForwardAnimSequence;
            break;
        case ECMDirection::ED_Back:
            Sequence = JogBackAnimSequence;
            break;
        case ECMDirection::ED_Left:
            Sequence = JogLeftAnimSequence;
            break;
        case ECMDirection::ED_Right:
            Sequence = JogRightAnimSequence;
            break;
        }
        break;
    default:
        return;
    }
    FSequencePlayerReference SequencePlayer;
    bool Result;
    USequencePlayerLibrary::ConvertToSequencePlayerPure(NodeReference, SequencePlayer, Result);
    USequencePlayerLibrary::SetSequenceWithInertialBlending(Context, SequencePlayer, Sequence, 0.2f);
}
