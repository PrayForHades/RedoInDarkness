// Fill out your copyright notice in the Description page of Project Settings.


#include "Interactables/KillZone.h"
#include "Player/RedoInDarknessCharacter.h"

AKillZone::AKillZone()
{

}

void AKillZone::BeginPlay()
{
	Super::BeginPlay();

	OnActorBeginOverlap.AddDynamic(this, &AKillZone::OnOverlapBegin);
}

void AKillZone::OnOverlapBegin(AActor* OverlappedActor, AActor* OtherActor)
{
	ARedoInDarknessCharacter* DarknessCharacter = Cast<ARedoInDarknessCharacter>(OtherActor);
	if (DarknessCharacter)
	{
		// calls death on the player
		DarknessCharacter->Death();
	}
}