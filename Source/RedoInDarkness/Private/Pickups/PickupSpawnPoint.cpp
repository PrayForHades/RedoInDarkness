#include "Pickups/PickupSpawnPoint.h"
#include "Pickups/Pickup.h"
#include "GameModes/RedoInDarknessGameMode.h"

#include "Kismet/GameplayStatics.h"

APickupSpawnPoint::APickupSpawnPoint()
{
	PrimaryActorTick.bCanEverTick = false;

	SpawnParams.Owner = this;
	SpawnParams.bNoFail = true;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
}

void APickupSpawnPoint::BeginPlay()
{
	Super::BeginPlay();

	DarknessGameMode = Cast<ARedoInDarknessGameMode>(UGameplayStatics::GetGameMode(this));
	
	DarknessGameMode->PhaseChangedDelegate.AddDynamic(this, &APickupSpawnPoint::OnPhaseChanged);

	SpawnPickup();
}

void APickupSpawnPoint::OnPhaseChanged(bool PhaseChanged)
{
	if (PhaseChanged == true)
	{
		DestroyPickup();
		SpawnPickup();
	}
}

void APickupSpawnPoint::SpawnPickup()
{
	if (PickupClass == nullptr) return;

	Pickup = GetWorld()->SpawnActor<APickup>(
		PickupClass, GetActorTransform(), SpawnParams);
}

void APickupSpawnPoint::DestroyPickup()
{
	if (Pickup == nullptr) return;

	Pickup->Destroy();
}