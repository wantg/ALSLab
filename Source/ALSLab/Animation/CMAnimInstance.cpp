#include "ALSLab/Animation/CMAnimInstance.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "SequencePlayerLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "KismetAnimationLibrary.h"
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

void UCMAnimInstance::NativeUpdateAnimation(float DeltaSeconds) {
    Super::NativeUpdateAnimation(DeltaSeconds);
    Debug();

    GaitPreviousFrame = Gait;
    Gait              = DesiredGait;

    Velocity                       = Character->GetCharacterMovement()->Velocity;
    VelocityAngle                  = UKismetAnimationLibrary::CalculateDirection(Velocity * FVector{1.0f, 1.0f, 0.0f}, Rotation);
    VelocityDirectionPreviousFrame = VelocityDirection;
    VelocityDirection              = CalculateDirection(VelocityDirection, VelocityAngle);

    LocationPreviousFrame = Location;
    Location              = GetOwningActor()->GetActorLocation();

    RotationPreviousFrame = Rotation;
    Rotation              = GetOwningActor()->GetActorRotation();

    Acceleration          = Character->GetCharacterMovement()->GetCurrentAcceleration();
    AccelerationAngle     = UKismetAnimationLibrary::CalculateDirection(Acceleration * FVector{1.0f, 1.0f, 0.0f}, Rotation);
    AccelerationDirection = CalculateDirection(AccelerationDirection, AccelerationAngle);
}

ECMDirection UCMAnimInstance::CalculateDirection(ECMDirection CurrentDirection, float Angle) {
    switch (CurrentDirection) {
    case ECMDirection::ED_Forward:
        if (FMath::Abs(Angle) < 65.0f) return CurrentDirection;
        break;
    case ECMDirection::ED_Back:
        if (FMath::Abs(Angle) > 180.0f - 45.0f - 20.0f) return CurrentDirection;
        break;
    case ECMDirection::ED_Left:
        if (Angle < -25.0f && Angle > -155.0f) return CurrentDirection;
        break;
    case ECMDirection::ED_Right:
        if (Angle > 25.0f && Angle < 155.0f) return CurrentDirection;
        break;
    }
    if (FMath::Abs(Angle) < 45.0f) {
        return ECMDirection::ED_Forward;
    } else if (FMath::Abs(Angle) > 180.0f - 45.0f) {
        return ECMDirection::ED_Back;
    } else {
        return Angle > 0 ? ECMDirection::ED_Right : ECMDirection::ED_Left;
    }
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

void UCMAnimInstance::Debug() {
    UKismetSystemLibrary::PrintString(GetWorld(), FString::Printf(TEXT("Gait: %s"), *UEnum::GetDisplayValueAsText(Gait).ToString()), true, true, FColor::White, 1.0f, "Gait");
    UKismetSystemLibrary::PrintString(GetWorld(), FString::Printf(TEXT("Velocity: %.4f"), Velocity.Size2D()), true, true, FLinearColor::Yellow, 1.0f, "Velocity");
    UKismetSystemLibrary::PrintString(GetWorld(), FString::Printf(TEXT("Acceleration: %.4f"), Acceleration.Size2D()), true, true, FLinearColor::Yellow, 1.0f, "Acceleration");
    UKismetSystemLibrary::PrintString(GetWorld(), FString::Printf(TEXT("Velocity Direction: %s"), *UEnum::GetDisplayValueAsText(VelocityDirection).ToString()), true, true, FColor::White, 1.0f, "VelocityDirection");
    UKismetSystemLibrary::PrintString(GetWorld(), FString::Printf(TEXT("Acceleration Direction: %s"), *UEnum::GetDisplayValueAsText(AccelerationDirection).ToString()), true, true, FColor::White, 1.0f, "AccelerationDirection");
    UKismetSystemLibrary::PrintString(GetWorld(), FString::Printf(TEXT("Velocity Dot Acceleration: %f"), FVector::DotProduct(Velocity.GetSafeNormal2D(0.0001f), Acceleration.GetSafeNormal2D(0.0001f))), true, true, FColor::Yellow, 1.0f, "Velocity_dot_Acceleration");

    FVector StartLocation = GetOwningActor()->GetActorLocation();
    StartLocation.Z       = 1.0f;

    FVector VelocityEndLocation = StartLocation + Velocity.GetClampedToMaxSize(100.0);
    UKismetSystemLibrary::DrawDebugArrow(
        this,                // const UObject* WorldContextObject,
        StartLocation,       // const FVector LineStart,
        VelocityEndLocation, // const FVector LineEnd,
        4.0f,                // float ArrowSize,
        FColor::Orange,      // FLinearColor LineColor,
        0.0f,                // float Duration=0.f,
        4.0f                 // float Thickness = 0.f,
        // EDrawDebugSceneDepthPriorityGroup DepthPriority = EDrawDebugSceneDepthPriorityGroup::World
    );

    UKismetSystemLibrary::DrawDebugString(
        this,                // const UObject* WorldContextObject,
        VelocityEndLocation, // const FVector TextLocation,
        "Velocity",          // const FString& Text,
        nullptr,             // class AActor* TestBaseActor = NULL,
        FColor::Orange       // FLinearColor TextColor = FLinearColor::White,
                             // float Duration=0.f
    );

    FVector AccelerationEndLocation = StartLocation + Acceleration.GetClampedToMaxSize(100.0);
    UKismetSystemLibrary::DrawDebugArrow(
        this,                    // const UObject* WorldContextObject,
        StartLocation,           // const FVector LineStart,
        AccelerationEndLocation, // const FVector LineEnd,
        4.0f,                    // float ArrowSize,
        FColor::Yellow,          // FLinearColor LineColor,
        0.0f,                    // float Duration=0.f,
        4.0f                     // float Thickness = 0.f,
                                 // EDrawDebugSceneDepthPriorityGroup DepthPriority = EDrawDebugSceneDepthPriorityGroup::World
    );

    UKismetSystemLibrary::DrawDebugString(
        this,                    // const UObject* WorldContextObject,
        AccelerationEndLocation, // const FVector TextLocation,
        "Acceleration",          // const FString& Text,
        nullptr,                 // class AActor* TestBaseActor = NULL,
        FColor::Yellow           // FLinearColor TextColor = FLinearColor::White,
                                 // float Duration=0.f
    );
}

void UCMAnimInstance::PivotStateOnBecomeRelevant(const FAnimUpdateContext& Context, const FAnimNodeReference& NodeReference) {
    AccelerationOnStartPivot = Acceleration;
}
