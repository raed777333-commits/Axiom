#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AxiomMovementState.h"
#include "AxiomCharacter.generated.h"

class UAxiomCharacterMovementComponent;
class UCameraComponent;

UCLASS()
class AXIOMUE5_API AAxiomCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AAxiomCharacter(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

    UFUNCTION(BlueprintPure, Category = "Axiom|Debug")
    FString RenderGameStateToText() const;

    UFUNCTION(BlueprintPure, Category = "Axiom|Debug")
    EAxiomMovementState GetCurrentMovementState() const;

    UFUNCTION(BlueprintPure, Category = "Axiom|Debug")
    float GetCurrentSpeedMps() const;

    UFUNCTION(BlueprintPure, Category = "Axiom|Debug")
    float GetSlideCooldownSec() const;

    UFUNCTION(BlueprintPure, Category = "Axiom|Debug")
    float GetCurrentStamina() const;

    UFUNCTION(BlueprintPure, Category = "Axiom|Debug")
    float GetMaxStamina() const;

protected:
    virtual void BeginPlay() override;

    void MoveForward(float Value);
    void MoveRight(float Value);
    void Turn(float Value);
    void LookUp(float Value);

    void StartSprint();
    void StopSprint();
    void StartADS();
    void StopADS();

    void BeginCrouchOrSlide();
    void EndCrouch();

    void BeginJumpAction();
    void EndJumpAction();
    void PauseGame();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Axiom|Camera")
    UCameraComponent* FirstPersonCamera;

private:
    UAxiomCharacterMovementComponent* GetAxiomMovement() const;
};
