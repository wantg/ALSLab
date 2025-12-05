#pragma once

#include "CharacterSpec.generated.h"

UENUM(BlueprintType)
enum class EPosture : uint8 {
    EP_Unarmed /* */ UMETA(DisplayName = "Unarmed"),
    EP_Pistol /*  */ UMETA(DisplayName = "Pistol"),
    EP_Rifle /*   */ UMETA(DisplayName = "Rifle"),
};

UENUM(BlueprintType)
enum class EGait : uint8 {
    EG_Walk /* */ UMETA(DisplayName = "Walk"),
    EG_Jog /*  */ UMETA(DisplayName = "Jog"),
};

USTRUCT(BlueprintType)
struct FCharacterMovementSetting {
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    float MaxWalkSpeed = 600.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    float MaxAcceleration = 2048.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    float BrakingDecelerationWalking = 2048.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    float BrakingFrictionFactor = 2.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    float BrakingFriction = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    bool UseSeparateBrakingFriction = false;
};
