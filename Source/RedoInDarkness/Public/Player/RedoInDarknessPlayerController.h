// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "RedoInDarknessPlayerController.generated.h"

class ARedoInDarknessHUD;
class ARedoInDarknessGameMode;
class ARedoInDarknessCharacter;
class UCharacterOverlay;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnFocusLostDelegate, bool, IsFocusLost);

UCLASS()
class REDOINDARKNESS_API ARedoInDarknessPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:

	//==============================================================
	// PROPERTIES & VARIABLES
	//==============================================================

	/* Delegates */

	UPROPERTY(BlueprintAssignable)
	FOnFocusLostDelegate IsFocusLost;

	//==============================================================
	// FUNCTIONS
	//==============================================================

	/*
		set HUD texts
	*/

	void SetHUDSpeed(float Speed);
	void SetHUDHealth(float Health, float MaxHealth);
	void SetHUDTime(float Time);

	UFUNCTION(BlueprintCallable)
	void HideCharacterOverlay();
	UFUNCTION(BlueprintCallable)
	void ShowCharacterOverlay();

protected:

	//==============================================================
	// PROPERTIES & VARIABLES
	//==============================================================

	// reference to HUD
	UPROPERTY(VisibleAnywhere)
	ARedoInDarknessHUD* DarknessHUD;

	// reference to DarknessGameMode
	UPROPERTY(VisibleAnywhere)
	ARedoInDarknessGameMode* DarknessGameMode;

	// reference to CharacterOverlay
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UCharacterOverlay> CharacterOverlay;

	// reference to DarknessCharacter
	UPROPERTY(VisibleAnywhere)
	ARedoInDarknessCharacter* DarknessCharacter;

	/*
		players on screen variables
	*/

	float HUDHealth;
	float HUDMaxHealth;
	bool bInitializeHealth = false;

	float HUDSpeed;
	bool bInitializeSpeed = false;

	float HUDTime;
	bool bInitializeTime = false;

	//==============================================================
	// FUNCTIONS
	//==============================================================

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	// called on posses
	virtual void OnPossess(APawn* InPawn) override;
	
	// add references if some are missing
	void PollInit();

	// when window loses focus
	void OnWindowFocusChanged(bool bIsFocused);
};
