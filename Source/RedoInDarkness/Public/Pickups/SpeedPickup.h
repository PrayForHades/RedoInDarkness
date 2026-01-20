#pragma once

#include "CoreMinimal.h"
#include "Pickups/Pickup.h"
#include "SpeedPickup.generated.h"


UCLASS()
class REDOINDARKNESS_API ASpeedPickup : public APickup
{
	GENERATED_BODY()

public:

	ASpeedPickup();
	
protected:

	// called when interacting with the sphere
	virtual void OnSphereOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);

	// speed with buff
	UPROPERTY(EditAnywhere)
	float SpeedAccelerationBuff = 3000.f;

	// buff duration
	UPROPERTY(EditAnywhere)
	float SpeedBuffTime = 30.f;
};
