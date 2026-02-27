#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "AxiomHUD.generated.h"

UCLASS()
class AXIOMUE5_API AAxiomHUD : public AHUD
{
    GENERATED_BODY()

public:
    virtual void DrawHUD() override;
};
