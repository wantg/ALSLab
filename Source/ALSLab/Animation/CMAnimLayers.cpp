#include "ALSLab/Animation/CMAnimLayers.h"
#include "SequencePlayerLibrary.h"
#include "ALSLab/Animation/CMAnimInstance.h"

UCMAnimLayers::UCMAnimLayers() {
    IdleAnimSequence = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Idle/MM_Unarmed_Idle_Ready"));
    WalkAnimSequence = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Cycle/Walk/MM_Unarmed_Walk_Fwd"));
    JogAnimSequence  = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Cycle/Jog/MM_Unarmed_Jog_Fwd"));
}

void UCMAnimLayers::NativeInitializeAnimation() {
    Super::NativeInitializeAnimation();
    BaseAnimInstance = Cast<UCMAnimInstance>(GetOwningComponent()->GetAnimInstance());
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
        Sequence = WalkAnimSequence;
        break;
    case EGait::EG_Jog:
        Sequence = JogAnimSequence;
        break;
    default:
        return;
    }
    FSequencePlayerReference SequencePlayer;
    bool Result;
    USequencePlayerLibrary::ConvertToSequencePlayerPure(NodeReference, SequencePlayer, Result);
    USequencePlayerLibrary::SetSequenceWithInertialBlending(Context, SequencePlayer, Sequence, 0.2f);
}
