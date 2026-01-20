// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CombatComponent.generated.h"

class ARedoInDarknessCharacter;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class REDOINDARKNESS_API UCombatComponent : public UActorComponent
{
	GENERATED_BODY()

public:	

	UCombatComponent();

	friend class ARedoInDarknessCharacter;


protected:

	virtual void BeginPlay() override;

	// reference to DarknessCharacter
	UPROPERTY()
	TObjectPtr<ARedoInDarknessCharacter> DarknessCharacter;

public:	

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
