#include "Interactables/Portals/PortalCheckpointLocation.h"
#include "GameModes/RedoInDarknessGameMode.h"
#include "Kismet/GameplayStatics.h"

void APortalCheckpointLocation::BeginPlay()
{
	Super::BeginPlay();

	LoadGameMode();
}

void APortalCheckpointLocation::LoadGameMode()
{
	// gets DarknessGameMode
	DarknessGameMode = Cast<ARedoInDarknessGameMode>(UGameplayStatics::GetGameMode(this));
	if (DarknessGameMode)
	{
		LoadLocation();
		Destroy();
	}
}

void APortalCheckpointLocation::LoadLocation()
{
	// saves the actors transform to the game mode
	DarknessGameMode->CheckpointPortalsTransform = GetActorTransform();
}