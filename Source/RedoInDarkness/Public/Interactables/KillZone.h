// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/TriggerBox.h"
#include "KillZone.generated.h"



UCLASS()
class REDOINDARKNESS_API AKillZone : public ATriggerBox
{
	GENERATED_BODY()

public:

	AKillZone();

protected:

	virtual void BeginPlay() override;

	// called after actor gets overlapped
	UFUNCTION()
	void OnOverlapBegin(AActor* OverlappedActor, AActor* OtherActor);
	
};
