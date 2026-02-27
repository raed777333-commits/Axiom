#include "AxiomGameMode.h"
#include "AxiomCharacter.h"
#include "AxiomHUD.h"

AAxiomGameMode::AAxiomGameMode()
{
    DefaultPawnClass = AAxiomCharacter::StaticClass();
    HUDClass = AAxiomHUD::StaticClass();
}
