#include "AxiomCharacter.h"

#include "AxiomCharacterMovementComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/PlayerController.h"

AAxiomCharacter::AAxiomCharacter(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer.SetDefaultSubobjectClass<UAxiomCharacterMovementComponent>(ACharacter::CharacterMovementComponentName))
{
    GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);
    JumpMaxCount = 1;
    JumpMaxHoldTime = 0.0f;

    FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
    FirstPersonCamera->SetupAttachment(GetCapsuleComponent());
    FirstPersonCamera->SetRelativeLocation(FVector(-10.0f, 0.0f, 64.0f));
    FirstPersonCamera->bUsePawnControlRotation = true;

    bUseControllerRotationYaw = true;
    GetCharacterMovement()->bOrientRotationToMovement = false;
    GetCharacterMovement()->AirControl = 0.25f;
}

void AAxiomCharacter::BeginPlay()
{
    Super::BeginPlay();
}

void AAxiomCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    check(PlayerInputComponent);

    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &AAxiomCharacter::MoveForward);
    PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &AAxiomCharacter::MoveRight);
    PlayerInputComponent->BindAxis(TEXT("Turn"), this, &AAxiomCharacter::Turn);
    PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &AAxiomCharacter::LookUp);

    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Pressed, this, &AAxiomCharacter::BeginJumpAction);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Released, this, &AAxiomCharacter::EndJumpAction);

    PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Pressed, this, &AAxiomCharacter::StartSprint);
    PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Released, this, &AAxiomCharacter::StopSprint);

    PlayerInputComponent->BindAction(TEXT("ADS"), IE_Pressed, this, &AAxiomCharacter::StartADS);
    PlayerInputComponent->BindAction(TEXT("ADS"), IE_Released, this, &AAxiomCharacter::StopADS);

    PlayerInputComponent->BindAction(TEXT("CrouchSlide"), IE_Pressed, this, &AAxiomCharacter::BeginCrouchOrSlide);
    PlayerInputComponent->BindAction(TEXT("CrouchSlide"), IE_Released, this, &AAxiomCharacter::EndCrouch);

    PlayerInputComponent->BindAction(TEXT("Pause"), IE_Pressed, this, &AAxiomCharacter::PauseGame);
}

void AAxiomCharacter::MoveForward(float Value)
{
    if (Controller && Value != 0.0f)
    {
        AddMovementInput(GetActorForwardVector(), Value);
    }
}

void AAxiomCharacter::MoveRight(float Value)
{
    if (Controller && Value != 0.0f)
    {
        AddMovementInput(GetActorRightVector(), Value);
    }
}

void AAxiomCharacter::Turn(float Value)
{
    AddControllerYawInput(Value);
}

void AAxiomCharacter::LookUp(float Value)
{
    AddControllerPitchInput(Value);
}

void AAxiomCharacter::StartSprint()
{
    if (UAxiomCharacterMovementComponent* Movement = GetAxiomMovement())
    {
        Movement->SetSprintRequested(true);
    }
}

void AAxiomCharacter::StopSprint()
{
    if (UAxiomCharacterMovementComponent* Movement = GetAxiomMovement())
    {
        Movement->SetSprintRequested(false);
    }
}

void AAxiomCharacter::StartADS()
{
    if (UAxiomCharacterMovementComponent* Movement = GetAxiomMovement())
    {
        Movement->SetADSRequested(true);
    }
}

void AAxiomCharacter::StopADS()
{
    if (UAxiomCharacterMovementComponent* Movement = GetAxiomMovement())
    {
        Movement->SetADSRequested(false);
    }
}

void AAxiomCharacter::BeginCrouchOrSlide()
{
    if (UAxiomCharacterMovementComponent* Movement = GetAxiomMovement())
    {
        if (Movement->TryStartSlide())
        {
            return;
        }
    }

    Crouch();
}

void AAxiomCharacter::EndCrouch()
{
    UnCrouch();
}

void AAxiomCharacter::BeginJumpAction()
{
    Jump();
}

void AAxiomCharacter::EndJumpAction()
{
    StopJumping();
}

void AAxiomCharacter::PauseGame()
{
    if (APlayerController* PC = Cast<APlayerController>(GetController()))
    {
        PC->SetPause(!PC->IsPaused());
    }
}

UAxiomCharacterMovementComponent* AAxiomCharacter::GetAxiomMovement() const
{
    return Cast<UAxiomCharacterMovementComponent>(GetCharacterMovement());
}

FString AAxiomCharacter::RenderGameStateToText() const
{
    const UAxiomCharacterMovementComponent* Movement = GetAxiomMovement();
    if (!Movement)
    {
        return TEXT("{\"error\":\"missing_movement_component\"}");
    }

    const FVector Location = GetActorLocation() / 100.0f;
    const FVector Velocity = GetVelocity() / 100.0f;

    return FString::Printf(
        TEXT("{\"coordinate_system\":\"origin=(UE world), units=meters\",\"player\":{\"x\":%.3f,\"y\":%.3f,\"z\":%.3f,\"vx\":%.3f,\"vy\":%.3f,\"vz\":%.3f,\"movement_state\":\"%s\",\"slide_cooldown\":%.2f,\"stamina\":%.2f,\"stamina_max\":%.2f}}"),
        Location.X,
        Location.Y,
        Location.Z,
        Velocity.X,
        Velocity.Y,
        Velocity.Z,
        *UEnum::GetValueAsString(Movement->GetAxiomMovementState()),
        Movement->GetSlideCooldownRemaining(),
        Movement->GetCurrentStamina(),
        Movement->GetMaxStamina());
}

EAxiomMovementState AAxiomCharacter::GetCurrentMovementState() const
{
    const UAxiomCharacterMovementComponent* Movement = GetAxiomMovement();
    return Movement ? Movement->GetAxiomMovementState() : EAxiomMovementState::Walk;
}

float AAxiomCharacter::GetCurrentSpeedMps() const
{
    return GetVelocity().Size2D() / 100.0f;
}

float AAxiomCharacter::GetSlideCooldownSec() const
{
    const UAxiomCharacterMovementComponent* Movement = GetAxiomMovement();
    return Movement ? Movement->GetSlideCooldownRemaining() : 0.0f;
}

float AAxiomCharacter::GetCurrentStamina() const
{
    const UAxiomCharacterMovementComponent* Movement = GetAxiomMovement();
    return Movement ? Movement->GetCurrentStamina() : 0.0f;
}

float AAxiomCharacter::GetMaxStamina() const
{
    const UAxiomCharacterMovementComponent* Movement = GetAxiomMovement();
    return Movement ? Movement->GetMaxStamina() : 100.0f;
}
