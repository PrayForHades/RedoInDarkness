#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Pickup.generated.h"

class UNiagaraComponent;
class UNiagaraSystem;
class USphereComponent;

UCLASS()
class REDOINDARKNESS_API APickup : public AActor
{
	GENERATED_BODY()
	
public:	

	APickup();

protected:

	// sphere for overlapping
	UPROPERTY(EditAnywhere)
	TObjectPtr<USphereComponent> OverlapSphere;

	// sound after pickup
	UPROPERTY(EditAnywhere)
	TObjectPtr<USoundBase> PickupSound;
	
	// actors mesh
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> PickupMesh;

	// actors special effect
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UNiagaraComponent> PickupEffectComponent;

	// after pickup effect
	UPROPERTY(EditAnywhere)
	TObjectPtr<UNiagaraSystem> PickupEffect;

	// constant items rotation rate
	UPROPERTY(EditAnywhere)
	float BaseTurnRate = 45.f;

	/* variables for floating */
	UPROPERTY(VisibleAnywhere)
	float RunningTime;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sine Parameters")
	float Amplitude = 0.25f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sine Parameters")
	float TimeConstant = 5.f;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	// function called when overlapping with sphere
	UFUNCTION()
	virtual void OnSphereOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);

	// for after getting destroyed
	virtual void Destroyed() override;

	float TransformedSin();

public:	


};
