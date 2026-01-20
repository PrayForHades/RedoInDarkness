#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PlayerSpawner.generated.h"

class ARedoInDarknessCharacter;

UCLASS()
class REDOINDARKNESS_API APlayerSpawner : public AActor
{
	GENERATED_BODY()
	
public:	

	APlayerSpawner();

protected:

	UPROPERTY(EditAnywhere)
	TSubclassOf<ARedoInDarknessCharacter> DarknessCharacterClass;

	FTimerHandle TimerHandle_DelayedSpawn;
	FActorSpawnParameters SpawnParams;
	UPROPERTY(EditAnywhere)
	float SpawnTimer = 0.5f;

	virtual void BeginPlay() override;

	void SpawnPlayer();

public:	

};
