#pragma once

UENUM(BlueprintType)
enum class ECMDirection : uint8 {
    ED_Up /*      */ UMETA(DisplayName = "Up"),
    ED_Down /*    */ UMETA(DisplayName = "Down"),
    ED_Left /*    */ UMETA(DisplayName = "Left"),
    ED_Right /*   */ UMETA(DisplayName = "Right"),
    ED_Forward /* */ UMETA(DisplayName = "Forward"),
    ED_Back /*    */ UMETA(DisplayName = "Back"),
};
