#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Data/PortalDataStructs.h"

#include "Portal.generated.h"

class UNiagaraComponent;
class UNiagaraSystem;
class USoundBase;
class UBoxComponent;
class ARedoInDarknessGameMode;
class UDataTable;

UCLASS()
class REDOINDARKNESS_API APortal : public AActor
{
	GENERATED_BODY()
	
public:	

	friend class ARedoInDarknessCharacter;

	//==============================================================
	// PROPERTIES & VARIABLES
	//==============================================================
	
	// portal mesh
	UPROPERTY(VisibleAnywhere)
	UNiagaraComponent* PortalMesh;
	// effect after interaction
	UPROPERTY(EditAnywhere)
	UParticleSystem* PortalInteractionEffect;
	// sound after interaction
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	USoundBase* PortalSound;
	UPROPERTY(EditAnywhere)
	USoundBase* PortalInteractionSound;

	// is checked to see if the portal is about to be destroyed
	UPROPERTY(VisibleAnywhere)
	bool bPendingKill = false;

	// reference to DarknessGameMode
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<ARedoInDarknessGameMode> DarknessGameMode;

	

	//==============================================================
	// FUNCTIONS
	//==============================================================

	APortal();

	void InitializePortal(const FName DesiredPortalID);

protected:
	
	//==============================================================
	// PROPERTIES & VARIABLES
	//==============================================================

	// reference to portal data table
	UPROPERTY(EditAnywhere, Category = "Portal")
	TObjectPtr<UDataTable> PortalDataTable;

	// reference to portal state
	UPROPERTY(VisibleAnywhere)
	EPortalState PortalState;

	// reference to DarknessCharacter
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<ARedoInDarknessCharacter> DarknessCharacter;

	// portals collionbox
	UPROPERTY(EditAnywhere)
	TObjectPtr<UBoxComponent> CollisionBox;


	//==============================================================
	// FUNCTIONS
	//==============================================================

	virtual void BeginPlay() override;

	// called after box gets overlapped
	UFUNCTION()
	virtual void OnBoxOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);

	void SpawnInteractionSound();
	
public:	

	

};
