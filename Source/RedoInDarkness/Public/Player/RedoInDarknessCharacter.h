// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"

#include "RedoInDarknessCharacter.generated.h"

class ARedoInDarknessPlayerController;
class ARedoInDarknessGameMode;
class UPointLightComponent;
class UCombatComponent;
class UBuffComponent;
class AEnemyBlockingActor;
class UCameraShakeComponent;
class USphereComponent;
class AEnemySpawner;
class ALichBeamScreenShake;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLocationChangedDelegate, FTransform, NewLocation);

USTRUCT(BlueprintType)
struct FLocationPackage
{
	GENERATED_BODY()

public:

	UPROPERTY()
	float Time;

	UPROPERTY()
	FVector Location;
};

UCLASS(config=Game)
class ARedoInDarknessCharacter : public ACharacter
{
	GENERATED_BODY()

	/** Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	class USpringArmComponent* CameraBoom;

	/** Follow camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	class UCameraComponent* FollowCamera;

	/** MappingContext */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputMappingContext* DarknessMappingContext;

	/** Jump Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* JumpAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* LookAction;

	/** Interact Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* InteractAction;

public:

	//==============================================================
	// PROPERTIES & VARIABLES
	//==============================================================

	/*
		Delegates
	*/

	UPROPERTY()
	FOnLocationChangedDelegate LocationChangedDelegate;

	// reference to DarknessPlayerController
	UPROPERTY(VisibleAnywhere)
	ARedoInDarknessPlayerController* DarknessPlayerController;

	// reference to DarknessGameMode
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<ARedoInDarknessGameMode> DarknessGameMode;

	UPROPERTY(VisibleAnywhere)
	AEnemySpawner* Spawner;

	/*
		mouse settings
	*/

	FTimerHandle TimerHandle_MouseSettings;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MouseSensitivity;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bInvertedLook;

	/*
		after game variables
	*/

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bVictory = false;

	UPROPERTY(VisibleAnywhere)
	bool bDying = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float AfterDeathTimeDialation = 0.05f;

	// sound for after speed buff expires
	UPROPERTY(EditAnywhere)
	TObjectPtr<USoundBase> SpeedBuffEndSound;

	UPROPERTY(EditAnywhere)
	float SpeedForRunningOnWater = 150.f;

	// spins players camera after death
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool bAfterDeathCameraSpin = false;

	//==============================================================
	// FUNCTIONS
	//==============================================================

	ARedoInDarknessCharacter();

	// do something after components get initialized
	virtual void PostInitializeComponents() override;

	// disable and enable player input
	void EnablePlayerInput();
	void DisablePlayerInput();

	/*
		change mouse settings
	*/
	UFUNCTION(BlueprintImplementableEvent)
	void ChangeMouseSensitivity();
	UFUNCTION(BlueprintImplementableEvent)
	void ChangeInvertedLook();

	// opens a window after death or winning
	UFUNCTION(BlueprintImplementableEvent)
	void OpenGameFinishedScreen();

	// death
	UFUNCTION(BlueprintCallable)
	void Death();

	/*
		update HUD
	*/
	void UpdateHUDSpeed();
	void UpdateHUDHealth();
	void UpdateHUDTime();

protected:

	//==============================================================
	// PROPERTIES & VARIABLES
	//==============================================================

	/** Companion position */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Companions")
	TObjectPtr<USpringArmComponent> CompanionSpot;

	/** Companion spawn location offset from player */
	UPROPERTY(EditAnywhere)
	FTransform CompanionSpawnOffset;

	/** Blocking Actors position */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USpringArmComponent> EnemyBlockerSpot;

	UPROPERTY(EditAnywhere)
	USphereComponent* ScreenShakeCollisionSphere;

	/*
		view adjustments based on speed
	*/

	UPROPERTY(EditAnywhere)
	float JumpZVelocityAdjustment = 1.f;
	UPROPERTY(EditAnywhere)
	float MaxJumpVelocity = 500.f;
	UPROPERTY(EditAnywhere)
	float MinJumpVelocity = 350.f;
	UPROPERTY(EditAnywhere)
	float FOVAdjustment = 0.12f;

	UPROPERTY(VisibleAnywhere)
	bool bAccelerationBuffEnabled = false;

	// players current speed
	UPROPERTY(VisibleAnywhere)
	float Speed;

	/* players health stats */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Health = 100.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxHealth = 100.f;

	// is set to true after death
	UPROPERTY(VisibleAnywhere)
	bool bDead = false;

	UPROPERTY()
	FTimerHandle TimerHandle_AfterDeath;
	UPROPERTY()
	FTimerHandle TimerHandle_LocationDelegateTimer;

	// reference to CombatComponent
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UCombatComponent> Combat;

	// reference to BuffComponent
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UBuffComponent> Buff;

	// class used for spawning
	UPROPERTY(EditAnywhere)
	TSubclassOf<AEnemyBlockingActor> EnemyBlockingActorClass;

	TDoubleLinkedList<FLocationPackage> LocationHistory;
	UPROPERTY(EditAnywhere)
	float MaxTimeRecorded = .5f;

	UPROPERTY(EditAnywhere)
	TSubclassOf<UCameraShakeComponent> CameraShakeComponent;

	UPROPERTY(VisibleAnywhere)
	TArray<ALichBeamScreenShake*> LichBeamScreenShakeArray;

	//==============================================================
	// FUNCTIONS
	//==============================================================

	/** Called for movement input */
	void Move(const FInputActionValue& Value);

	/** Called for looking input */
	void Look(const FInputActionValue& Value);

	// called when interacting
	void Interact();

	// APawn interface
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	virtual void BeginPlay() override;
	void SpawnEnemyBlocker();
	virtual void Tick(float DeltaTime) override;

	void ChangeMouseSettings();

	/*
		adjust these things in tick based on speed
	*/
	void ChangeFieldOfViewBasedOnSpeed(float DeltaTime);
	void ChangeJumpVelocityBasedOnSpeed();
	void ChangeAccelerationBasedOnSpeed();
	void ChangeAcceleration(float Acceleration);

	// called afted death
	void AfterDeath();
	void AfterDeathCameraSpin(float DeltaTime);

	void ScreamLocation();

	void AddLocationLag();
	void SaveLocationPackage(FLocationPackage& Package);

	// called when interacting with the sphere
	UFUNCTION()
	void OnScreenShakeSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	UFUNCTION()
	void OnScreenShakeSphereEndOverlap(UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

public:

	/** Returns CameraBoom subobject **/
	FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }
	/** Returns FollowCamera subobject **/
	FORCEINLINE class UCameraComponent* GetFollowCamera() const { return FollowCamera; }

	const FTransform GetCompanionSpawnLocation();
	FORCEINLINE class USpringArmComponent* GetCompanionSpot() const { return CompanionSpot; }

	UFUNCTION(BlueprintCallable)
	FORCEINLINE class ARedoInDarknessPlayerController* GetDarknessPlayerController() const { return DarknessPlayerController; }
	FORCEINLINE UBuffComponent* GetBuff() const { return Buff; }
	FORCEINLINE bool IsDead() const { return bDead; }

	FORCEINLINE float GetMaxHealth() const { return MaxHealth; }
	FORCEINLINE float GetHealth() const { return Health; }
	FORCEINLINE void SetHealth(float Amount) { Health = Amount; }
	FORCEINLINE float GetSpeed() const { return Speed; }
	FORCEINLINE bool SetAccelerationBuff(bool AccelerationBuff) { return bAccelerationBuffEnabled = AccelerationBuff; }

	FVector GetDelayedPlayersLocation();

	FORCEINLINE void SetSpawner(AEnemySpawner* TempSpawner) { Spawner = TempSpawner; }

};