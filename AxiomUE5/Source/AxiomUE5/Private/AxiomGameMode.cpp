#include "AxiomGameMode.h"
#include "AxiomCharacter.h"
#include "AxiomHUD.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Engine/CollisionProfile.h"
#include "Engine/DirectionalLight.h"
#include "Engine/ExponentialHeightFog.h"
#include "Engine/SkyLight.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerStart.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
    static const FName AxiomAutoFloorTag(TEXT("Axiom_AutoFloor"));
    static const FName AxiomAutoPlayerStartTag(TEXT("Axiom_AutoPlayerStart"));
}

AAxiomGameMode::AAxiomGameMode()
    : AutoFloorMesh(nullptr)
    , AutoFloorMaterial(nullptr)
{
    DefaultPawnClass = AAxiomCharacter::StaticClass();
    HUDClass = AAxiomHUD::StaticClass();

    static ConstructorHelpers::FObjectFinder<UStaticMesh> FloorMeshFinder(TEXT("/Engine/BasicShapes/Plane.Plane"));
    if (FloorMeshFinder.Succeeded())
    {
        AutoFloorMesh = FloorMeshFinder.Object;
    }

    static ConstructorHelpers::FObjectFinder<UMaterialInterface> FloorMaterialFinder(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
    if (FloorMaterialFinder.Succeeded())
    {
        AutoFloorMaterial = FloorMaterialFinder.Object;
    }
}

void AAxiomGameMode::BeginPlay()
{
    Super::BeginPlay();
    EnsureMinimalPlayableWorld();
}

void AAxiomGameMode::EnsureMinimalPlayableWorld()
{
    UWorld* World = GetWorld();
    if (!World)
    {
        return;
    }

    EnsureFloor(World);
    EnsurePlayerStart(World);
    EnsureLighting(World);
}

void AAxiomGameMode::EnsureFloor(UWorld* World)
{
    if (!World || !AutoFloorMesh)
    {
        return;
    }

    for (TActorIterator<AStaticMeshActor> It(World); It; ++It)
    {
        if (It->Tags.Contains(AxiomAutoFloorTag))
        {
            return;
        }
    }

    FActorSpawnParameters SpawnParams;
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    AStaticMeshActor* FloorActor = World->SpawnActor<AStaticMeshActor>(
        AStaticMeshActor::StaticClass(),
        FVector(0.0f, 0.0f, 0.0f),
        FRotator::ZeroRotator,
        SpawnParams);

    if (!FloorActor)
    {
        return;
    }

    UStaticMeshComponent* FloorMeshComponent = FloorActor->GetStaticMeshComponent();
    FloorMeshComponent->SetStaticMesh(AutoFloorMesh);
    FloorMeshComponent->SetCollisionProfileName(UCollisionProfile::BlockAll_ProfileName);
    FloorMeshComponent->SetMobility(EComponentMobility::Static);
    FloorMeshComponent->SetWorldScale3D(FVector(250.0f, 250.0f, 1.0f));
    if (AutoFloorMaterial)
    {
        FloorMeshComponent->SetMaterial(0, AutoFloorMaterial);
    }

    FloorActor->SetActorLocation(FVector(0.0f, 0.0f, 0.0f));
    FloorActor->Tags.Add(AxiomAutoFloorTag);
}

void AAxiomGameMode::EnsurePlayerStart(UWorld* World)
{
    if (!World)
    {
        return;
    }

    for (TActorIterator<APlayerStart> It(World); It; ++It)
    {
        return;
    }

    FActorSpawnParameters SpawnParams;
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    APlayerStart* PlayerStart = World->SpawnActor<APlayerStart>(
        APlayerStart::StaticClass(),
        FVector(0.0f, 0.0f, 220.0f),
        FRotator::ZeroRotator,
        SpawnParams);

    if (PlayerStart)
    {
        PlayerStart->Tags.Add(AxiomAutoPlayerStartTag);
    }
}

void AAxiomGameMode::EnsureLighting(UWorld* World)
{
    if (!World)
    {
        return;
    }

    bool bHasDirectionalLight = false;
    bool bHasSkyLight = false;
    bool bHasSkyAtmosphere = false;
    bool bHasFog = false;

    for (TActorIterator<ADirectionalLight> It(World); It; ++It)
    {
        bHasDirectionalLight = true;
        break;
    }
    for (TActorIterator<ASkyLight> It(World); It; ++It)
    {
        bHasSkyLight = true;
        break;
    }
    for (TActorIterator<ASkyAtmosphere> It(World); It; ++It)
    {
        bHasSkyAtmosphere = true;
        break;
    }
    for (TActorIterator<AExponentialHeightFog> It(World); It; ++It)
    {
        bHasFog = true;
        break;
    }

    FActorSpawnParameters SpawnParams;
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

    if (!bHasDirectionalLight)
    {
        World->SpawnActor<ADirectionalLight>(
            ADirectionalLight::StaticClass(),
            FVector(0.0f, 0.0f, 2000.0f),
            FRotator(-35.0f, 45.0f, 0.0f),
            SpawnParams);
    }

    if (!bHasSkyLight)
    {
        World->SpawnActor<ASkyLight>(
            ASkyLight::StaticClass(),
            FVector::ZeroVector,
            FRotator::ZeroRotator,
            SpawnParams);
    }

    if (!bHasSkyAtmosphere)
    {
        World->SpawnActor<ASkyAtmosphere>(
            ASkyAtmosphere::StaticClass(),
            FVector::ZeroVector,
            FRotator::ZeroRotator,
            SpawnParams);
    }

    if (!bHasFog)
    {
        World->SpawnActor<AExponentialHeightFog>(
            AExponentialHeightFog::StaticClass(),
            FVector::ZeroVector,
            FRotator::ZeroRotator,
            SpawnParams);
    }
}
