// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "LichController.generated.h"

UCLASS()
class REDOINDARKNESS_API ALichController : public AAIController
{
	GENERATED_BODY()
	
public:

	ALichController();
	virtual void OnPossess(APawn* InPawn) override;

protected:



public:



};
