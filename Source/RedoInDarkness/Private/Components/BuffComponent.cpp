#include "Components/BuffComponent.h"
#include "Player/RedoInDarknessCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"


UBuffComponent::UBuffComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

}

void UBuffComponent::BeginPlay()
{
	Super::BeginPlay();

	
}

void UBuffComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	HealRampUp(DeltaTime);
}

void UBuffComponent::Heal(float HealAmount, float HealingTime)
{
	bHealing = true;
	HealingRate = HealAmount / HealingTime;
	AmountToHeal += HealAmount;
}

void UBuffComponent::HealRampUp(float DeltaTime)
{
	if (!bHealing || DarknessCharacter == nullptr || DarknessCharacter->IsDead()) return;

	const float HealThisFrame = HealingRate * DeltaTime;
	// sets health to the float we created above
	DarknessCharacter->SetHealth(FMath::Clamp(DarknessCharacter->GetHealth() + HealThisFrame, 0.f, DarknessCharacter->GetMaxHealth()));
	// updates players HUD with the updated health
	DarknessCharacter->UpdateHUDHealth();
	// removes the amount to heal based on how much we healed this tick
	AmountToHeal -= HealThisFrame;

	// checks if amount to heal is less or 0 and if characters current health is greater or same as max health
	if (AmountToHeal <= 0.f || DarknessCharacter->GetHealth() >= DarknessCharacter->GetMaxHealth())
	{
		// stops the healing
		bHealing = false;
		AmountToHeal = 0.f;
	}
}

void UBuffComponent::SetInitialAcceleration(float BaseAcceleration)
{
	InitialBaseAcceleration = BaseAcceleration;
}

void UBuffComponent::BuffAcceleration(float SpeedAcceleration, float BuffTime)
{
	if (DarknessCharacter == nullptr) return;

	// calls a function to reset speed
	DarknessCharacter->GetWorldTimerManager().SetTimer(
		SpeedBuffTimer,
		this,
		&UBuffComponent::ResetSpeeds,
		BuffTime
	);

	if (DarknessCharacter->GetCharacterMovement())
	{
		// sets max walk speed to the buffed number
		DarknessCharacter->GetCharacterMovement()->MaxAcceleration = SpeedAcceleration;
		DarknessCharacter->SetAccelerationBuff(true);
	}
}

void UBuffComponent::ResetSpeeds()
{
	if (DarknessCharacter == nullptr || DarknessCharacter->GetCharacterMovement() == nullptr) return;
	// sets max walk speed to the initial speed
	DarknessCharacter->SetAccelerationBuff(false);

	if (DarknessCharacter->SpeedBuffEndSound)
	{
		// makes a sound when the speed buff ends
		UGameplayStatics::PlaySoundAtLocation(
			this,
			DarknessCharacter->SpeedBuffEndSound,
			DarknessCharacter->GetActorLocation()
		);
	}
}