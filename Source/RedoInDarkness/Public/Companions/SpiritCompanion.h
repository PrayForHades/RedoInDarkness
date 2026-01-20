#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "SpiritCompanion.generated.h"

class ARedoInDarknessGameMode;
class ARedoInDarknessCharacter;

class UStaticMeshComponent;
class UPointLightComponent;
class UMaterialInstance;

UCLASS()
class REDOINDARKNESS_API ASpiritCompanion : public AActor
{
	GENERATED_BODY()
	
public:	

	ASpiritCompanion();

protected:

	// companions mesh
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> SpiritCompanionMesh;	

	// companions light
	UPROPERTY(EditAnywhere)
	TObjectPtr<UPointLightComponent> SpiritLight;

	// reference to DarknessGameMode
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<ARedoInDarknessGameMode> DarknessGameMode;

	// reference to DarknessCharacter
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<ARedoInDarknessCharacter> DarknessCharacter;

	UPROPERTY(VisibleAnywhere)
	float RunningTime;

	/* parameters for attaching to and detaching from player */
	UPROPERTY(EditAnywhere)
	float TimeElapsed;
	UPROPERTY(EditAnywhere)
	float TimeTillAttachment = 125.f;
	UPROPERTY(EditAnywhere)
	float AttachmentDistance = 1.f;
	UPROPERTY(EditAnywhere)
	float DetachmentSpeed = 0.1f;
	UPROPERTY(VisibleAnywhere)
	bool bCompanionNeedsAttaching = false;
	UPROPERTY(VisibleAnywhere)
	bool bCompanionNeedsDetaching = false;

	UPROPERTY()
	bool bSecondPhasePlaying;

	/* parameters for floating */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sine Parameters")
	float Amplitude = 1.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sine Parameters")
	float TimeConstant = 5.f;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	// makes the companion float
	void LerpCompanion(float DeltaTime);

	// attach or detach companion to player
	void AttachCompanionToPlayer(float DeltaTime);
	void DetachCompanionFromPlayer(float DeltaTime);

	void DestroyCompanion();

	// sine calculation for floating
	UFUNCTION(BlueprintPure)
	float TransformedSin();

public:	

	FORCEINLINE bool SetCompanionDetachment(bool NeedsDetaching) { return bCompanionNeedsDetaching = NeedsDetaching; }

};
