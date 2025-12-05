#include "ALSLab/Player/CMPlayerController.h"
#include "InputMappingContext.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "ALSLab/Character/CMCharacter.h"
#include "ALSLab/Character/CharacterSpec.h"

ACMPlayerController::ACMPlayerController() {
    InputMappingContexts = {
        LoadObject<UInputMappingContext>(nullptr, TEXT("/Game/ALSLab/Input/IMC_Movement")),
    };
    IA_Move = LoadObject<UInputAction>(nullptr, TEXT("/Game/ALSLab/Input/IA_Move"));
    IA_Look = LoadObject<UInputAction>(nullptr, TEXT("/Game/ALSLab/Input/IA_Look"));
    IA_Jump = LoadObject<UInputAction>(nullptr, TEXT("/Game/ALSLab/Input/IA_Jump"));
    IA_Aim  = LoadObject<UInputAction>(nullptr, TEXT("/Game/ALSLab/Input/IA_Aim"));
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

    EnhancedInputComponent->BindAction(IA_Move, /* */ ETriggerEvent::Triggered, /* */ this, &ThisClass::IA_Move_Handle);
    EnhancedInputComponent->BindAction(IA_Look, /* */ ETriggerEvent::Triggered, /* */ this, &ThisClass::IA_Look_Handle);
    EnhancedInputComponent->BindAction(IA_Jump, /* */ ETriggerEvent::Started, /*   */ this, &ThisClass::IA_Jump_Handle);
    EnhancedInputComponent->BindAction(IA_Jump, /* */ ETriggerEvent::Completed, /* */ this, &ThisClass::IA_Jump_Handle);
    EnhancedInputComponent->BindAction(IA_Aim, /*  */ ETriggerEvent::Started, /*   */ this, &ThisClass::IA_Aim_Handle);
    EnhancedInputComponent->BindAction(IA_Aim, /*  */ ETriggerEvent::Completed, /* */ this, &ThisClass::IA_Aim_Handle);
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

    if (Params.Key == EKeys::PageUp && Params.Event == EInputEvent::IE_Released) {
        UGameplayStatics::SetGlobalTimeDilation(this, FMath::Clamp((UGameplayStatics::GetGlobalTimeDilation(this) + 0.1f), 0.1f, 2.0f));
    } else if (Params.Key == EKeys::PageDown && Params.Event == EInputEvent::IE_Released) {
        UGameplayStatics::SetGlobalTimeDilation(this, FMath::Clamp((UGameplayStatics::GetGlobalTimeDilation(this) - 0.1f), 0.1f, 1.0f));
    } else if (Params.Key == EKeys::Home && Params.Event == EInputEvent::IE_Released) {
        UGameplayStatics::SetGlobalTimeDilation(this, 1.0f);
    } else if (Params.Key == EKeys::End && Params.Event == EInputEvent::IE_Released) {
        UGameplayStatics::SetGlobalTimeDilation(this, 0.1f);
    }

    return Super::InputKey(Params);
}

void ACMPlayerController::IA_Move_Handle(const FInputActionValue& Value) {
    if (!IsValid(GetPawn())) return;

    const FVector2D MovementVector = Value.Get<FVector2D>();

    // Find which way is forward
    const FRotator YawRotation(0.f, GetControlRotation().Yaw, 0.f);
    const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
    const FVector RightDirection   = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

    GetPawn()->AddMovementInput(ForwardDirection, MovementVector.Y);
    GetPawn()->AddMovementInput(RightDirection, MovementVector.X);
}

void ACMPlayerController::IA_Look_Handle(const FInputActionValue& Value) {
    const FVector2D LookAxisVector = Value.Get<FVector2D>();

    AddYawInput(LookAxisVector.X);
    AddPitchInput(LookAxisVector.Y);
}

void ACMPlayerController::IA_Jump_Handle(const FInputActionInstance& ActionInstance) {
    if (!IsValid(GetCharacter())) return;
    ETriggerEvent TriggerEvent = ActionInstance.GetTriggerEvent();

    if (TriggerEvent == ETriggerEvent::Started) {
        GetCharacter()->Jump();
    } else if (TriggerEvent == ETriggerEvent::Completed) {
        GetCharacter()->StopJumping();
    }
}

void ACMPlayerController::IA_Aim_Handle(const FInputActionInstance& ActionInstance) {
    ETriggerEvent TriggerEvent = ActionInstance.GetTriggerEvent();

    if (TriggerEvent == ETriggerEvent::Started) {
        Character->SetGait(EGait::EG_Walk);
    } else if (TriggerEvent == ETriggerEvent::Completed) {
        Character->SetGait(EGait::EG_Jog);
    }
}
