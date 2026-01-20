#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Data/GameTimerStructs.h"

#include "RedoInDarknessGameMode.generated.h"

class APortal;
class APortalStartLocation;
class APortalCheckpointLocation;
class ASun;
class ARedoInDarknessCharacter;
class ASpiritCompanion;
class AEnemySpawner;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPhaseDelegate, bool, PhaseChanged);

UCLASS(minimalapi)
class ARedoInDarknessGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:

	//==============================================================
	// PROPERTIES & VARIABLES
	//==============================================================

	/* starting and checkpoint portal transforms */
	UPROPERTY(VisibleAnywhere)
	FTransform StartingPortalsTransform;
	UPROPERTY(VisibleAnywhere)
	FTransform CheckpointPortalsTransform;

	/* variables for players transform after taking portal */
	UPROPERTY(VisibleAnywhere)
	FVector PlayerTeleportLocationOffset;
	UPROPERTY(VisibleAnywhere)
	FVector SpeedAfterTakingPortal;

	UPROPERTY(VisibleAnywhere)
	FGameTimerData GameTimerData;
	// variable for tracking how long the match is going for
	UPROPERTY(VisibleAnywhere)
	float GameTime;

	// is checked to see if pet should stop moving
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bPausePetMovement = false;

	// adjusted based on current level in blueprint
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 LevelByInt = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAudioComponent* GameMusic;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAudioComponent* GameMusicTwo;

	UPROPERTY(VisibleAnywhere)
	float SecondPhaseEndingMusicDelay;

	UPROPERTY()
	FOnPhaseDelegate PhaseChangedDelegate;

	//==============================================================
	// FUNCTIONS
	//==============================================================

	ARedoInDarknessGameMode();

	// plays a sequence at the start of the map
	UFUNCTION(BlueprintImplementableEvent)
	void PlayTestSequence();

	/* functions for changing phases */
	void ChangePhaseToCheckpoint();
	void ChangePhaseToRedo();
	void ChangePhaseToVictory();

	void AnnouncePhaseTransition();
	void PlayVictoryMusic();
	void PlaySecondPhaseMusic();
	void PlaySecondPhaseEndingMusic();
	
	// change UI to game end
	void ChangeUI();

	// starts timer for game time
	void StartGameTime();
	// pauses game time timer
	void PauseGameTime();

	void PlaySecondPhaseLoopMusic();
	void PlaySecondPhaseEndingLoopMusic();

protected:

	//==============================================================
	// PROPERTIES & VARIABLES
	//==============================================================

	// reference to portal
	UPROPERTY(VisibleAnywhere, Category = "Portal")
	APortal* Portal;
	UPROPERTY(EditAnywhere, Category = "Portal")
	TSubclassOf<APortal> PortalClass;

	UPROPERTY(VisibleAnywhere)
	AEnemySpawner* EnemySpawner;
	UPROPERTY(EditAnywhere)
	TSubclassOf<AEnemySpawner> EnemySpawnerClass;

	// parameters for spawns
	FActorSpawnParameters SpawnParams;

	UPROPERTY()
	FTimerHandle TimerHandle_SpawnPortal;
	UPROPERTY()
	FTimerHandle TimerHandle_DelayedPhasing;
	UPROPERTY()
	FTimerHandle TimerHandle_TimeDialation;
	UPROPERTY()
	FTimerHandle TimerHandle_MusicDelay;

	UPROPERTY(EditAnywhere, Category = "Portal")
	float TimeDialation = 0.1f;

	// reference to Sun
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<ASun> Sun;

	// reference to DarknessCharacter
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<ARedoInDarknessCharacter> DarknessCharacter;

	// reference to SpiritCompanion
	UPROPERTY(VisibleAnywhere, Category = "Companions")
	TObjectPtr<ASpiritCompanion> SpiritCompanion;
	UPROPERTY(EditAnywhere, Category = "Companions")
	TSubclassOf<ASpiritCompanion> SpiritCompanionClass;

	UPROPERTY(EditDefaultsOnly)
	USoundWave* SecondPhaseBeginningSoundWave;
	UPROPERTY(EditDefaultsOnly)
	USoundWave* SecondPhaseEndingBeginningSoundWave;

	UPROPERTY(EditDefaultsOnly)
	USoundBase* FirstPhaseMusic;
	UPROPERTY(EditDefaultsOnly)
	USoundBase* SecondPhaseBeginningMusic;
	UPROPERTY(EditDefaultsOnly)
	USoundBase* SecondPhaseLoopMusic;
	UPROPERTY(EditDefaultsOnly)
	USoundBase* SecondPhaseEndingBeginningMusic;
	UPROPERTY(EditDefaultsOnly)
	USoundBase* SecondPhaseEndingLoopMusic;

	//==============================================================
	// FUNCTIONS
	//==============================================================

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	// function to manage time
	void ManageGameTime(float DeltaTime);

	// spawns portal
	void SpawnPortal(const FName DesiredPortalsID, const FTransform PortalsLocation);
	void DelayedPortalSpawn();
	
	// spawns companion
	void SpawnCompanion();
	void DespawnCompanion();

	// changes suns location
	void SetDaylight();
	void SetNightlight();

	// slows time
	void SlowTime();
	void RestoreTime();
	void StopEnemies();

	// changes phase
	void FirstPhase();
	void SecondPhase();
	// teleports player
	void TeleportPlayer();

public:
	
	FORCEINLINE void SetSun(ASun* TempSun) { Sun = TempSun; }
	FORCEINLINE void SetCharacter(ARedoInDarknessCharacter* TempChar) { DarknessCharacter = TempChar; }
	FORCEINLINE void SetCompanion(ASpiritCompanion* TempSpiritCompanion) { SpiritCompanion = TempSpiritCompanion; }

	FORCEINLINE float GetTimeDialation() const { return TimeDialation; }

	UFUNCTION(BlueprintCallable)
	FORCEINLINE float GetGameTime() const { return GameTime; }
	UFUNCTION(BlueprintCallable)
	FORCEINLINE class ARedoInDarknessCharacter* GetDarknessCharacter() const { return DarknessCharacter; }
};