#pragma once

#include "CoreMinimal.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "AxiomMovementState.h"
#include "AxiomCharacterMovementComponent.generated.h"

UCLASS(ClassGroup = Movement, meta = (BlueprintSpawnableComponent))
class AXIOMUE5_API UAxiomCharacterMovementComponent : public UCharacterMovementComponent
{
    GENERATED_BODY()

public:
    UAxiomCharacterMovementComponent();

    virtual void TickComponent(float DeltaTime, enum ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
    virtual float GetMaxSpeed() const override;

    void SetSprintRequested(bool bRequested);
    void SetADSRequested(bool bRequested);
    bool TryStartSlide();

    UFUNCTION(BlueprintPure, Category = "Axiom|Movement")
    EAxiomMovementState GetAxiomMovementState() const { return AxiomMovementState; }

    UFUNCTION(BlueprintPure, Category = "Axiom|Movement")
    float GetSlideCooldownRemaining() const { return SlideCooldownRemaining; }

    UFUNCTION(BlueprintPure, Category = "Axiom|Movement")
    bool IsSliding() const { return bSlideActive; }

    UFUNCTION(BlueprintPure, Category = "Axiom|Movement")
    float GetCurrentStamina() const { return CurrentStamina; }

    UFUNCTION(BlueprintPure, Category = "Axiom|Movement")
    float GetMaxStamina() const { return MaxStamina; }

protected:
    void UpdateMovementState();
    void UpdateSlide(float DeltaTime);

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Axiom|Speeds")
    float WalkSpeedCm = 300.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Axiom|Speeds")
    float SprintSpeedCm = 650.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Axiom|Speeds")
    float CrouchSpeedCm = 150.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Axiom|Speeds")
    float ADSSpeedCm = 100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Axiom|Slide")
    float SlideStartSpeedCm = 750.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Axiom|Slide")
    float SlideEndSpeedCm = 300.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Axiom|Slide")
    float SlideDurationSec = 0.8f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Axiom|Slide")
    float SlideCooldownSec = 1.5f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Axiom|Stamina")
    float MaxStamina = 100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Axiom|Stamina")
    float SprintDrainPerSecond = 18.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Axiom|Stamina")
    float StaminaRegenPerSecond = 20.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Axiom|Stamina")
    float SlideStaminaCost = 16.0f;

private:
    UPROPERTY(VisibleAnywhere, Category = "Axiom|Movement")
    EAxiomMovementState AxiomMovementState = EAxiomMovementState::Walk;

    bool bSprintRequested = false;
    bool bADSRequested = false;
    bool bSlideActive = false;

    float SlideElapsedSec = 0.0f;
    float SlideCooldownRemaining = 0.0f;
    FVector SlideDirection = FVector::ForwardVector;
    float CurrentStamina = 100.0f;
};
