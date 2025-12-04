#include "ALSLab/Player/CMPlayerController.h"
#include "InputMappingContext.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "ALSLab/Character/CMCharacter.h"

#define CharacterPerfom(Function)                                                           \
    if (ACMCharacterPlayer* CMCharacterPlayer = Cast<ACMCharacterPlayer>(GetCharacter())) { \
        CMCharacterPlayer->Function();                                                      \
    }

ACMPlayerController::ACMPlayerController() {
    InputMappingContexts = {
        LoadObject<UInputMappingContext>(nullptr, TEXT("/Game/ALSLab/Input/IMC_Movement")),
    };
    JumpAction = LoadObject<UInputAction>(nullptr, TEXT("/Game/ALSLab/Input/IA_Jump"));
    MoveAction = LoadObject<UInputAction>(nullptr, TEXT("/Game/ALSLab/Input/IA_Move"));
    LookAction = LoadObject<UInputAction>(nullptr, TEXT("/Game/ALSLab/Input/IA_Look"));
}

void ACMPlayerController::OnPossess(APawn* aPawn) {
    Super::OnPossess(aPawn);
    Character = Cast<ACMCharacter>(aPawn);
}

void ACMPlayerController::SetupInputComponent() {
    Super::SetupInputComponent();

    UEnhancedInputLocalPlayerSubsystem* InputSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
    if (!IsValid(InputSubsystem)) return;

    for (UInputMappingContext* Context : InputMappingContexts) {
        InputSubsystem->AddMappingContext(Context, 0);
    }

    UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent);
    if (!IsValid(EnhancedInputComponent)) return;

    EnhancedInputComponent->BindAction(JumpAction, /*           */ ETriggerEvent::Started, /*   */ this, &ThisClass::Jump);
    EnhancedInputComponent->BindAction(JumpAction, /*           */ ETriggerEvent::Completed, /* */ this, &ThisClass::StopJumping);
    EnhancedInputComponent->BindAction(MoveAction, /*           */ ETriggerEvent::Triggered, /* */ this, &ThisClass::Move);
    EnhancedInputComponent->BindAction(LookAction, /*           */ ETriggerEvent::Triggered, /* */ this, &ThisClass::Look);
}

bool ACMPlayerController::InputKey(const FInputKeyEventArgs& Params) {
    if (!bShowMouseCursor) {
        if (Params.Key == EKeys::Escape && Params.Event == EInputEvent::IE_Released) {
            UWidgetBlueprintLibrary::SetInputMode_GameAndUIEx(this);
            bShowMouseCursor = true;
            return false;
        }
    } else {
        if (Params.Key == EKeys::LeftMouseButton && Params.Event == EInputEvent::IE_Released) {
            UWidgetBlueprintLibrary::SetInputMode_GameOnly(this);
            bShowMouseCursor = false;
            return false;
        }
    }
    if (Params.Key == EKeys::One && Params.Event == EInputEvent::IE_Released) {
        Character->SetPosture(EPosture::EP_Unarmed);
    } else if (Params.Key == EKeys::Two && Params.Event == EInputEvent::IE_Released) {
        Character->SetPosture(EPosture::EP_Pistol);
    } else if (Params.Key == EKeys::Three && Params.Event == EInputEvent::IE_Released) {
        Character->SetPosture(EPosture::EP_Rifle);
    }

    return Super::InputKey(Params);
}

void ACMPlayerController::Move(const FInputActionValue& Value) {
    if (!IsValid(GetPawn())) return;

    const FVector2D MovementVector = Value.Get<FVector2D>();

    // Find which way is forward
    const FRotator YawRotation(0.f, GetControlRotation().Yaw, 0.f);
    const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
    const FVector RightDirection   = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

    GetPawn()->AddMovementInput(ForwardDirection, MovementVector.Y);
    GetPawn()->AddMovementInput(RightDirection, MovementVector.X);
}

void ACMPlayerController::Look(const FInputActionValue& Value) {
    const FVector2D LookAxisVector = Value.Get<FVector2D>();

    AddYawInput(LookAxisVector.X);
    AddPitchInput(LookAxisVector.Y);
}

void ACMPlayerController::Jump() {
    if (!IsValid(GetCharacter())) return;

    GetCharacter()->Jump();
}

void ACMPlayerController::StopJumping() {
    if (!IsValid(GetCharacter())) return;

    GetCharacter()->StopJumping();
}
