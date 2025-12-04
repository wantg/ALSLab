#include "ALSLab/Animation/CMAnimInstance.h"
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
}

void UCMAnimInstance::NativeThreadSafeUpdateAnimation(float DeltaTime) {
    Super::NativeThreadSafeUpdateAnimation(DeltaTime);
}
