#include "ALSLab/Animation/CMAnimInstance.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "SequencePlayerLibrary.h"
#include "ALSLab/Character/CMCharacter.h"

void UCMAnimInstance::NativeInitializeAnimation() {

    Super::NativeInitializeAnimation();

    Character = Cast<ACMCharacter>(GetOwningActor());

#if WITH_EDITOR
    const auto* World{GetWorld()};

    if (IsValid(World) && !World->IsGameWorld() && !IsValid(Character)) {
        // Use default objects for editor preview.
        Character = GetMutableDefault<ACMCharacter>();
    }
#endif

    UnarmedIdleAnimSequence = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Unarmed/Idle/MM_Unarmed_Idle_Ready"));
    PistolIdleAnimSequence  = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Pistol/Idle/MM_Pistol_Idle_ADS"));
    RifleIdleAnimSequence   = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/ALSLab/Animations/Rifle/Idle/MM_Rifle_Idle_ADS"));
}

void UCMAnimInstance::NativeThreadSafeUpdateAnimation(float DeltaTime) {
    Super::NativeThreadSafeUpdateAnimation(DeltaTime);
    Velocity = Character->GetCharacterMovement()->Velocity;
}

void UCMAnimInstance::IdleOnUpdate(const FAnimUpdateContext& Context, const FAnimNodeReference& NodeReference) {
    UAnimSequenceBase* Sequence = nullptr;
    switch (Posture) {
    case EPosture::EP_Unarmed:
        Sequence = UnarmedIdleAnimSequence;
        break;
    case EPosture::EP_Pistol:
        Sequence = PistolIdleAnimSequence;
        break;
    case EPosture::EP_Rifle:
        Sequence = RifleIdleAnimSequence;
        break;
    default:
        return;
    }
    FSequencePlayerReference SequencePlayer;
    bool Result;
    USequencePlayerLibrary::ConvertToSequencePlayerPure(NodeReference, SequencePlayer, Result);
    USequencePlayerLibrary::SetSequenceWithInertialBlending(Context, SequencePlayer, Sequence, 0.2f);
}
