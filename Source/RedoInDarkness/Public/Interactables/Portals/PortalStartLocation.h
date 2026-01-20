// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Interactables/Portals/PortalLocationBase.h"
#include "PortalStartLocation.generated.h"

class ARedoInDarknessGameMode;

UCLASS()
class REDOINDARKNESS_API APortalStartLocation : public APortalLocationBase
{
	GENERATED_BODY()
	
public:

	/*
		variables for players transform after taking portal
	*/

	UPROPERTY(EditAnywhere)
	FVector PlayerTeleportLocationOffset;
	UPROPERTY(EditAnywhere)
	FVector SpeedAfterTakingPortal{ 200.f, 0.f, 0.f };

	// loads game mode
	void LoadGameMode();
	// sends locations to the game mode
	void LoadLocation();

protected:

	virtual void BeginPlay() override;

	// reference to DarknessGameMode
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<ARedoInDarknessGameMode> DarknessGameMode;

};
