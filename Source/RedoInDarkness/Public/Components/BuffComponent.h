#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BuffComponent.generated.h"

class ARedoInDarknessCharacter;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class REDOINDARKNESS_API UBuffComponent : public UActorComponent
{
	GENERATED_BODY()

public:	

	//==============================================================
	// PROPERTIES & VARIABLES
	//==============================================================

	friend class ARedoInDarknessCharacter;

	//==============================================================
	// FUNCTIONS
	//==============================================================

	UBuffComponent();
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// heals player
	void Heal(float HealAmount, float HealingTime);
	// increases players acceleration
	void BuffAcceleration(float SpeedAcceleration, float BuffTime);

	// sets initial speed
	void SetInitialAcceleration(float BaseAcceleration);

protected:

	//==============================================================
	// PROPERTIES & VARIABLES
	//==============================================================

	// reference to DarknessCharacter
	UPROPERTY()
	TObjectPtr<ARedoInDarknessCharacter> DarknessCharacter;

	/**
	* Heal buff
	*/

	bool bHealing = false;
	float HealingRate = 0.f;
	float AmountToHeal = 0.f;

	/**
	* Speed buff
	*/

	FTimerHandle SpeedBuffTimer;
	float InitialBaseAcceleration;

	//==============================================================
	// FUNCTIONS
	//==============================================================

	// ramps up healing
	void HealRampUp(float DeltaTime);

	// resets speed
	void ResetSpeeds();

public:	


		
};
