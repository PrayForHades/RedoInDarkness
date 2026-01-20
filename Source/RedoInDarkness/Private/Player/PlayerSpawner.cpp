#include "Player/PlayerSpawner.h"
#include "Player/RedoInDarknessCharacter.h"
#include "GameModes/RedoInDarknessGameMode.h"
#include "Kismet/GameplayStatics.h"

APlayerSpawner::APlayerSpawner()
{
 	PrimaryActorTick.bCanEverTick = false;

	SpawnParams.Owner = this;
	SpawnParams.bNoFail = true;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
}

void APlayerSpawner::BeginPlay()
{
	Super::BeginPlay();
	
	if (DarknessCharacterClass)
	{
		GetWorldTimerManager().SetTimer(TimerHandle_DelayedSpawn, this, &APlayerSpawner::SpawnPlayer, SpawnTimer, false);
	}
}

void APlayerSpawner::SpawnPlayer()
{
	ARedoInDarknessCharacter* DarknessCharacter = GetWorld()->SpawnActor<ARedoInDarknessCharacter>(
		DarknessCharacterClass, GetActorLocation(), GetActorRotation(), SpawnParams);

	Destroy();
}