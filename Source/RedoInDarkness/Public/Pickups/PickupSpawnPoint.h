#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PickupSpawnPoint.generated.h"

class APickup;
class ARedoInDarknessGameMode;

UCLASS()
class REDOINDARKNESS_API APickupSpawnPoint : public AActor
{
	GENERATED_BODY()
	
public:	

	APickupSpawnPoint();

	void SpawnPickup();
	void DestroyPickup();

protected:

	// parameters for spawns
	FActorSpawnParameters SpawnParams;

	UPROPERTY(EditAnywhere)
	TSubclassOf<APickup> PickupClass;

	UPROPERTY(VisibleAnywhere)
	APickup* Pickup = nullptr;

	// reference to DarknessGameMode
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<ARedoInDarknessGameMode> DarknessGameMode;

	virtual void BeginPlay() override;

	UFUNCTION()
	void OnPhaseChanged(bool PhaseChanged);

public:	


};
