#pragma once

#include "CoreMinimal.h"
#include "Pickups/Pickup.h"
#include "HealthPickup.generated.h"


UCLASS()
class REDOINDARKNESS_API AHealthPickup : public APickup
{
	GENERATED_BODY()
	
public:

	AHealthPickup();

protected:

	// how much players health to recover
	UPROPERTY(EditAnywhere)
	float HealAmount = 50.f;

	// in how much time to recover the health
	UPROPERTY(EditAnywhere)
	float HealingTime = 5.f;

	// called when interacting with the sphere
	virtual void OnSphereOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	) override;

};
