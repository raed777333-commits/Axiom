#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "AxiomGameMode.generated.h"

class UMaterialInterface;
class UStaticMesh;

UCLASS()
class AXIOMUE5_API AAxiomGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AAxiomGameMode();
    virtual void BeginPlay() override;

private:
    void EnsureMinimalPlayableWorld();
    void EnsureFloor(UWorld* World);
    void EnsurePlayerStart(UWorld* World);
    void EnsureLighting(UWorld* World);

    UPROPERTY()
    UStaticMesh* AutoFloorMesh;

    UPROPERTY()
    UMaterialInterface* AutoFloorMaterial;
};
