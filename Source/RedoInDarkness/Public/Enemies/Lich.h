#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Data/LichStates.h"
#include "Lich.generated.h"

class ALichController;
class AEnemySpawner;
class ARedoInDarknessCharacter;
class UFloatingPawnMovement;
class USkeletalMeshComponent;
class UCapsuleComponent;
class USpringArmComponent;
class UNiagaraComponent;
class ALichBeamEnd;
class UArrowComponent;
class ALichBeamScreenShake;

UCLASS()
class REDOINDARKNESS_API ALich : public APawn
{
	GENERATED_BODY()

public:

	//==============================================================
	// PROPERTIES & VARIABLES
	//==============================================================

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UAnimMontage* SpawnMontage;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float SpawnAnimationLength = 1.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UAnimMontage* CastMontage;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float CastingAnimationLength = 1.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FVector PlayersLocation;

	//==============================================================
	// FUNCTIONS
	//==============================================================

	ALich();


protected:

	//==============================================================
	// PROPERTIES & VARIABLES
	//==============================================================

	UPROPERTY(VisibleAnywhere)
	ARedoInDarknessCharacter* DarknessCharacter;

	FActorSpawnParameters SpawnParams;
	UPROPERTY(EditAnywhere)
	TSubclassOf<ALichBeamEnd> LichBeamEndClass;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	ALichBeamEnd* LichBeamEnd;
	UPROPERTY(EditDefaultsOnly)
	UArrowComponent* LichBeamEndSpawnArrow;

	UPROPERTY(EditAnywhere)
	TSubclassOf<ALichBeamScreenShake> LichBeamScreenShakeClass;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	ALichBeamScreenShake* LichBeamScreenShake;

	/** Beam position */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Companions", meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* BeamArm;	

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundBase* GlideSound;

	UPROPERTY(VisibleAnywhere)
	ALichController* LichController;

	UPROPERTY(VisibleAnywhere)
	AEnemySpawner* Spawner;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ELichStates LichState = ELichStates::ELS_Spawning;

	FTimerHandle TimerHandle_ChangeLocation;
	FTimerHandle TimerHandle_CastTimer;
	FTimerHandle TimerHandle_LocationLag;
	FTimerHandle TimerHandle_DelayedVisibility;
	FTimerHandle TimerHandle_DelayedBeamPhase;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bEndAttack = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bAttackEnded = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float StartingBeamWidth = 150.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float CurrentBeamWidth;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector BeamEndLocation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector LocationToMoveTo;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector DelayedPlayersLocation;

	FCollisionQueryParams QueryParams;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UFloatingPawnMovement* LichMovement;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UCapsuleComponent* CapsuleCollision;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USkeletalMeshComponent* SkeletalMesh;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UNiagaraComponent* BeamComponent;

	//==============================================================
	// FUNCTIONS
	//==============================================================

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UFUNCTION()
	void GetPlayersLocation(FTransform NewLocation);

	void ChangeLocation();
	FVector CalculateLocation();
	void AsignLocation();
	void SetMoveToLocation();

	UFUNCTION(BlueprintImplementableEvent)
	void MoveToLocation();
	UFUNCTION(BlueprintCallable)
	void PreparingToAttack();
	void Attack();

	void EnableVisibility();

public:

	FORCEINLINE void SetSpawner(AEnemySpawner* TempSpawner) { Spawner = TempSpawner; }
	FORCEINLINE FVector GetBeamStartLocation() const { return SkeletalMesh->GetSocketLocation(FName("BeamStart")); }
	FORCEINLINE ALichBeamEnd* GetLichBeamEnd() { return LichBeamEnd; }
	FORCEINLINE ALichBeamScreenShake* GetLichBeamScreenShake() { return LichBeamScreenShake; }

	UFUNCTION(BlueprintCallable)
	FVector GetDelayedPlayersLocation();
};
