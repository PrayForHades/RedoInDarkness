// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "RedoInDarknessHUD.generated.h"

class UCharacterOverlay;
class UUserWidget;

UCLASS()
class REDOINDARKNESS_API ARedoInDarknessHUD : public AHUD
{
	GENERATED_BODY()

public:

	UPROPERTY(EditAnywhere)
	TSubclassOf<UUserWidget> CharacterOverlayClass;
	void AddCharacterOverlay();

	UPROPERTY()
	TObjectPtr<UCharacterOverlay> CharacterOverlay;
	
};
