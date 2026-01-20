// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PortalLocationBase.generated.h"

class UBoxComponent;
class UNiagaraComponent;

UCLASS()
class REDOINDARKNESS_API APortalLocationBase : public AActor
{
	GENERATED_BODY()
	
public:	

	APortalLocationBase();

protected:

	// portal effect
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UNiagaraComponent> PortalEffectComponent;

	// portal collision box
	UPROPERTY(EditAnywhere)
	TObjectPtr<UBoxComponent> CollisionBox;

public:	


};
