#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EnemySpawner.generated.h"

class ARedoInDarknessCharacter;
class AEnemyBlockingActor;
class UBoxComponent;
class ALich;

UCLASS()
class REDOINDARKNESS_API AEnemySpawner : public AActor
{
	GENERATED_BODY()
	
public:	

	friend class AEnemyBlockingActor;

	AEnemySpawner();

	void SpawnEnemy();


protected:

	// reference to the player
	UPROPERTY()
	ARedoInDarknessCharacter* DarknessCharacter;

	// area which the spawner spawns enemies in
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UBoxComponent* SpawnBox;

	// class used for spawning
	UPROPERTY(EditAnywhere)
	TSubclassOf<ALich> LichClass;

	UPROPERTY(EditAnywhere)
	TArray<ALich*> LichArray;

	// parameters for spawns
	FActorSpawnParameters SpawnParams;
	UPROPERTY()
	FTimerHandle TimerHandle_SpawnLocationFinder;

	UPROPERTY(EditAnywhere)
	float TimeForEnemySpawning = 10.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FTransform PlayersLocation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DistanceX = 4500.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DistanceY = 2000.f;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	UFUNCTION()
	void ChangeLocation(FTransform NewLocation);

	FVector FindEnemySpawnLocation();

public:	

	void AdjustLichTimeDialation();
	FVector GetSpawnBoxBounds();

};
