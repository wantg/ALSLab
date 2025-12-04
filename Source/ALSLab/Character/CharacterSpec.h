#pragma once

UENUM(BlueprintType)
enum class EPosture : uint8 {
    EP_Unarmed /* */ UMETA(DisplayName = "Unarmed"),
    EP_Pistol /*  */ UMETA(DisplayName = "Pistol"),
    EP_Rifle /*   */ UMETA(DisplayName = "Rifle"),
};
