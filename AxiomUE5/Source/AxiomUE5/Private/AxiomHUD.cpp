#include "AxiomHUD.h"

#include "AxiomCharacter.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"

void AAxiomHUD::DrawHUD()
{
    Super::DrawHUD();

    APlayerController* PC = GetOwningPlayerController();
    if (!PC || !Canvas)
    {
        return;
    }

    APawn* Pawn = PC->GetPawn();
    const AAxiomCharacter* Character = Cast<AAxiomCharacter>(Pawn);
    if (!Character)
    {
        return;
    }

    const FVector LocM = Character->GetActorLocation() / 100.0f;
    const FVector VelMps = Character->GetVelocity() / 100.0f;
    const FString StateLabel = UEnum::GetValueAsString(Character->GetCurrentMovementState());
    const float Speed = Character->GetCurrentSpeedMps();
    const float SlideCd = Character->GetSlideCooldownSec();
    const float Stamina = Character->GetCurrentStamina();
    const float MaxStamina = FMath::Max(Character->GetMaxStamina(), 1.0f);
    const float StaminaPct = (Stamina / MaxStamina) * 100.0f;

    TArray<FString> Lines;
    Lines.Add(TEXT("AXIOM MOVEMENT DEBUG"));
    Lines.Add(FString::Printf(TEXT("State: %s"), *StateLabel));
    Lines.Add(FString::Printf(TEXT("Speed: %.2f m/s"), Speed));
    Lines.Add(FString::Printf(TEXT("Stamina: %.1f / %.1f (%.0f%%)"), Stamina, MaxStamina, StaminaPct));
    Lines.Add(FString::Printf(TEXT("Slide Cooldown: %.2f s"), SlideCd));
    Lines.Add(FString::Printf(TEXT("Position (m): X %.2f  Y %.2f  Z %.2f"), LocM.X, LocM.Y, LocM.Z));
    Lines.Add(FString::Printf(TEXT("Velocity (m/s): X %.2f  Y %.2f  Z %.2f"), VelMps.X, VelMps.Y, VelMps.Z));

    const float StartX = 24.0f;
    float Y = 24.0f;
    constexpr float LineHeight = 18.0f;
    const FLinearColor Color = FLinearColor(0.22f, 0.92f, 1.0f, 1.0f);

    for (const FString& Line : Lines)
    {
        DrawText(Line, Color, StartX, Y, GEngine->GetSmallFont(), 1.0f, false);
        Y += LineHeight;
    }
}
