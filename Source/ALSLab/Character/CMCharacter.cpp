#include "ALSLab/Character/CMCharacter.h"
#include "Components/SkeletalMeshComponent.h"

ACMCharacter::ACMCharacter() {
    PrimaryActorTick.bCanEverTick = false;

    GetMesh()->SetRelativeLocation(FVector{0.f, 0.f, -90.f});
    GetMesh()->SetRelativeRotation(FRotator{0.f, -90.f, 0.f});
    GetMesh()->SetSkeletalMeshAsset(LoadObject<USkeletalMesh>(nullptr, TEXT("/Game/Characters/Heroes/Mannequin/Meshes/SKM_Manny")));
    GetMesh()->SetAnimInstanceClass(LoadClass<UAnimInstance>(nullptr, TEXT("/Game/ALSLab/Animations/ABP_Character_Base.ABP_Character_Base_C")));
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
