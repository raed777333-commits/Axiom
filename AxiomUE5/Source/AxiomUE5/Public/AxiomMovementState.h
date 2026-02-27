#pragma once

#include "AxiomMovementState.generated.h"

UENUM(BlueprintType)
enum class EAxiomMovementState : uint8
{
    Walk UMETA(DisplayName = "Walk"),
    Sprint UMETA(DisplayName = "Sprint"),
    Slide UMETA(DisplayName = "Slide"),
    Crouch UMETA(DisplayName = "Crouch"),
    Jump UMETA(DisplayName = "Jump"),
    ADS UMETA(DisplayName = "ADS")
};
