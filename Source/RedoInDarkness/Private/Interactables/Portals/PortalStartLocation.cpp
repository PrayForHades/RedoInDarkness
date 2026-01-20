#include "Interactables/Portals/PortalStartLocation.h"
#include "GameModes/RedoInDarknessGameMode.h"
#include "Kismet/GameplayStatics.h"

void APortalStartLocation::BeginPlay()
{
	Super::BeginPlay();

	LoadGameMode();
}

void APortalStartLocation::LoadGameMode()
{
	// gets GameMode
	DarknessGameMode = Cast<ARedoInDarknessGameMode>(UGameplayStatics::GetGameMode(this));
	if (DarknessGameMode)
	{
		LoadLocation();
		Destroy();
	}
}

void APortalStartLocation::LoadLocation()
{
	// transfers the settings to game mode
	DarknessGameMode->StartingPortalsTransform = GetActorTransform();
	DarknessGameMode->PlayerTeleportLocationOffset = PlayerTeleportLocationOffset;
	DarknessGameMode->SpeedAfterTakingPortal = SpeedAfterTakingPortal;
}