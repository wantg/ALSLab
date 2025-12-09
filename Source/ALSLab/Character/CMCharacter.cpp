#include "ALSLab/Character/CMCharacter.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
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

    MovementSettings = {
        {EGait::EG_Jog, FCharacterMovementSetting{800.0f, 800.0f, 1200.0f, 1.0f, 0.0f, true}},
        {EGait::EG_Walk, FCharacterMovementSetting{250.0f, 250.0f, 250.0f, 1.0f, 0.0f, true}},
    };
}

void ACMCharacter::BeginPlay() {
    Super::BeginPlay();
    SetGait(Gait);
    if (IAnimInstanceInterface* AnimInstanceInterface = Cast<IAnimInstanceInterface>(GetMesh()->GetAnimInstance())) {
        AnimInstanceInterface->SetGait(Gait);
    }
    GetMesh()->LinkAnimClassLayers(LoadClass<UAnimInstance>(nullptr, TEXT("/Game/ALSLab/Animations/ABP_Character_Layers.ABP_Character_Layers_C")));
}

void ACMCharacter::Tick(float DeltaTime) {
    Super::Tick(DeltaTime);
}

void ACMCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) {
    Super::SetupPlayerInputComponent(PlayerInputComponent);
}

// ============================== Posture ==============================
void ACMCharacter::SetPosture(EPosture NewPosture) {
    Posture = NewPosture;
    switch (Posture) {
    case EPosture::EP_Unarmed:
        GetMesh()->LinkAnimClassLayers(LoadClass<UAnimInstance>(nullptr, TEXT("/Game/ALSLab/Animations/ABP_Character_Layers.ABP_Character_Layers_C")));
        break;
    case EPosture::EP_Pistol:
        GetMesh()->LinkAnimClassLayers(LoadClass<UAnimInstance>(nullptr, TEXT("/Game/ALSLab/Animations/ABP_Character_Layers_Pistol.ABP_Character_Layers_Pistol_C")));
        break;
    case EPosture::EP_Rifle:
        GetMesh()->LinkAnimClassLayers(LoadClass<UAnimInstance>(nullptr, TEXT("/Game/ALSLab/Animations/ABP_Character_Layers_Rifle.ABP_Character_Layers_Rifle_C")));
        break;
    }
}

// ============================== Gait ==============================
void ACMCharacter::SetGait(EGait NewGait) {
    Gait = NewGait;
    if (IAnimInstanceInterface* AnimInstanceInterface = Cast<IAnimInstanceInterface>(GetMesh()->GetAnimInstance())) {
        AnimInstanceInterface->SetGait(Gait);
    }
    if (FCharacterMovementSetting* MovementSetting = MovementSettings.Find(Gait)) {
        GetCharacterMovement()->MaxWalkSpeed                = MovementSetting->MaxWalkSpeed;
        GetCharacterMovement()->MaxAcceleration             = MovementSetting->MaxAcceleration;
        GetCharacterMovement()->BrakingDecelerationWalking  = MovementSetting->BrakingDecelerationWalking;
        GetCharacterMovement()->BrakingFrictionFactor       = MovementSetting->BrakingFrictionFactor;
        GetCharacterMovement()->BrakingFriction             = MovementSetting->BrakingFriction;
        GetCharacterMovement()->bUseSeparateBrakingFriction = MovementSetting->UseSeparateBrakingFriction;
    }
}
