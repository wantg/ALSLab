#include "ALSLab/Animation/CMAnimLayers.h"
#include "SequencePlayerLibrary.h"

UCMAnimLayers::UCMAnimLayers() {
    IdleAnimSequence = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Idle/MM_Unarmed_Idle_Ready"));
}

void UCMAnimLayers::IdleOnUpdate(const FAnimUpdateContext& Context, const FAnimNodeReference& NodeReference) {
    FSequencePlayerReference SequencePlayer;
    bool Result;
    USequencePlayerLibrary::ConvertToSequencePlayerPure(NodeReference, SequencePlayer, Result);
    USequencePlayerLibrary::SetSequenceWithInertialBlending(Context, SequencePlayer, IdleAnimSequence, 0.2f);
}
