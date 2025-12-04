#include "ALSLab/Character/CMCharacter.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "ALSLab/Animation/AnimInstanceInterface.h"

ACMCharacter::ACMCharacter() {
    PrimaryActorTick.bCanEverTick = false;

    GetMesh()->SetRelativeLocation(FVector{0.f, 0.f, -90.f});
    GetMesh()->SetRelativeRotation(FRotator{0.f, -90.f, 0.f});
    GetMesh()->SetSkeletalMeshAsset(LoadObject<USkeletalMesh>(nullptr, TEXT("/Game/Characters/Heroes/Mannequin/Meshes/SKM_Manny")));
    GetMesh()->SetAnimInstanceClass(LoadClass<UAnimInstance>(nullptr, TEXT("/Game/ALSLab/Animations/ABP_Character_Base.ABP_Character_Base_C")));

    SpringArm = CreateDefaultSubobject<USpringArmComponent>("SpringArm");
    SpringArm->SetupAttachment(GetRootComponent());
    SpringArm->TargetArmLength         = 300.f;
    SpringArm->SocketOffset            = FVector{30.0f, 50.0f, 50.0f};
    SpringArm->bUsePawnControlRotation = true;

    Camera = CreateDefaultSubobject<UCameraComponent>("Camera");
    Camera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);
    Camera->bUsePawnControlRotation = false;
}

void ACMCharacter::BeginPlay() {
    Super::BeginPlay();
}

void ACMCharacter::Tick(float DeltaTime) {
    Super::Tick(DeltaTime);
}

void ACMCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) {
    Super::SetupPlayerInputComponent(PlayerInputComponent);
}

void ACMCharacter::SetPosture(EPosture NewPosture) {
    Posture = NewPosture;
    if (IAnimInstanceInterface* AnimInstanceInterface = Cast<IAnimInstanceInterface>(GetMesh()->GetAnimInstance())) {
        AnimInstanceInterface->SetPosture(Posture);
    }
}
