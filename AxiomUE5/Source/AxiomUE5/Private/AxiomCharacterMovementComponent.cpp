#include "AxiomCharacterMovementComponent.h"
#include "GameFramework/Character.h"

UAxiomCharacterMovementComponent::UAxiomCharacterMovementComponent()
{
    MaxWalkSpeed = WalkSpeedCm;
    MaxWalkSpeedCrouched = CrouchSpeedCm;
    BrakingDecelerationWalking = 1800.0f;
    BrakingFrictionFactor = 1.6f;
    GravityScale = 1.0f;
    JumpZVelocity = 396.0f; // ~0.8m jump (cm/s)
    CurrentStamina = MaxStamina;
}

void UAxiomCharacterMovementComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    SlideCooldownRemaining = FMath::Max(0.0f, SlideCooldownRemaining - DeltaTime);

    const bool bHasMoveInput = !Acceleration.IsNearlyZero();
    const bool bCanDrainSprint =
        bSprintRequested &&
        IsMovingOnGround() &&
        !IsCrouching() &&
        !bADSRequested &&
        !bSlideActive &&
        bHasMoveInput &&
        CurrentStamina > 0.0f;

    if (bCanDrainSprint)
    {
        CurrentStamina = FMath::Max(0.0f, CurrentStamina - SprintDrainPerSecond * DeltaTime);
    }
    else
    {
        CurrentStamina = FMath::Min(MaxStamina, CurrentStamina + StaminaRegenPerSecond * DeltaTime);
    }

    if (bSlideActive)
    {
        UpdateSlide(DeltaTime);
    }

    UpdateMovementState();
}

float UAxiomCharacterMovementComponent::GetMaxSpeed() const
{
    if (bSlideActive)
    {
        const float Alpha = FMath::Clamp(SlideElapsedSec / FMath::Max(SlideDurationSec, KINDA_SMALL_NUMBER), 0.0f, 1.0f);
        return FMath::Lerp(SlideStartSpeedCm, SlideEndSpeedCm, Alpha);
    }

    if (IsFalling())
    {
        return WalkSpeedCm;
    }

    if (IsCrouching())
    {
        return CrouchSpeedCm;
    }

    if (bADSRequested)
    {
        return ADSSpeedCm;
    }

    if (bSprintRequested && CurrentStamina > 0.0f)
    {
        return SprintSpeedCm;
    }

    return WalkSpeedCm;
}

void UAxiomCharacterMovementComponent::SetSprintRequested(bool bRequested)
{
    bSprintRequested = bRequested;
}

void UAxiomCharacterMovementComponent::SetADSRequested(bool bRequested)
{
    bADSRequested = bRequested;
}

bool UAxiomCharacterMovementComponent::TryStartSlide()
{
    if (bSlideActive || SlideCooldownRemaining > 0.0f)
    {
        return false;
    }

    ACharacter* OwnerCharacter = CharacterOwner;
    if (!OwnerCharacter || !IsMovingOnGround())
    {
        return false;
    }

    const FVector HorizontalVelocity = FVector(Velocity.X, Velocity.Y, 0.0f);
    if (HorizontalVelocity.SizeSquared() < FMath::Square(200.0f))
    {
        return false;
    }

    if (!bSprintRequested || CurrentStamina < SlideStaminaCost)
    {
        return false;
    }

    bSlideActive = true;
    SlideElapsedSec = 0.0f;
    SlideCooldownRemaining = SlideCooldownSec;
    SlideDirection = HorizontalVelocity.GetSafeNormal();
    CurrentStamina = FMath::Max(0.0f, CurrentStamina - SlideStaminaCost);
    OwnerCharacter->Crouch();
    return true;
}

void UAxiomCharacterMovementComponent::UpdateSlide(float DeltaTime)
{
    SlideElapsedSec += DeltaTime;
    const float Duration = FMath::Max(SlideDurationSec, KINDA_SMALL_NUMBER);
    const float Alpha = FMath::Clamp(SlideElapsedSec / Duration, 0.0f, 1.0f);
    const float TargetSpeed = FMath::Lerp(SlideStartSpeedCm, SlideEndSpeedCm, Alpha);

    Velocity.X = SlideDirection.X * TargetSpeed;
    Velocity.Y = SlideDirection.Y * TargetSpeed;

    if (SlideElapsedSec >= Duration || !IsMovingOnGround())
    {
        bSlideActive = false;
    }
}

void UAxiomCharacterMovementComponent::UpdateMovementState()
{
    if (bSlideActive)
    {
        AxiomMovementState = EAxiomMovementState::Slide;
        return;
    }

    if (IsFalling())
    {
        AxiomMovementState = EAxiomMovementState::Jump;
        return;
    }

    if (IsCrouching())
    {
        AxiomMovementState = EAxiomMovementState::Crouch;
        return;
    }

    if (bADSRequested)
    {
        AxiomMovementState = EAxiomMovementState::ADS;
        return;
    }

    if (bSprintRequested && CurrentStamina > 0.0f && Velocity.Size2D() > WalkSpeedCm + 10.0f)
    {
        AxiomMovementState = EAxiomMovementState::Sprint;
        return;
    }

    AxiomMovementState = EAxiomMovementState::Walk;
}
