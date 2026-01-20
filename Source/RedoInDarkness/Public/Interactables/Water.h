#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Water.generated.h"

class UStaticMeshComponent;
class UBoxComponent;
class ARedoInDarknessCharacter;

UCLASS()
class REDOINDARKNESS_API AWater : public AActor
{
	GENERATED_BODY()
	
public:	

	AWater();

protected:

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	// reference to DarknessCharacter
	UPROPERTY(VisibleAnywhere)
	ARedoInDarknessCharacter* DarknessCharacter;

	// actors mesh
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> WaterMesh;

	// actors overlap box
	UPROPERTY(EditAnywhere)
	TObjectPtr<UBoxComponent> OverlapBox;

	// variable for running on water
	UPROPERTY(VisibleAnywhere)
	bool bTooSlow = false;

	// enabled when overlapping player
	UPROPERTY(VisibleAnywhere)
	bool bOverlappingPlayer = false;

	UPROPERTY()
	FTimerHandle TimerHandle_WaterOverlapTimer;

	// called when box gets overlapped
	UFUNCTION()
	virtual void OnBoxOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);

	// called when box overlap ends
	UFUNCTION()
	void OnBoxOverlapEnd(
		UPrimitiveComponent* OverlappedComp, 
		AActor* OtherActor, 
		UPrimitiveComponent* OtherComp, 
		int32 OtherBodyIndex);

	// checks if player is fast enough
	void IsPlayerFastEnough();

};
