#include "GameModes/RedoInDarknessGameMode.h"
#include "Player/RedoInDarknessCharacter.h"
#include "Player/RedoInDarknessPlayerController.h"
#include "Interactables/Portal.h"
#include "Interactables/Portals/PortalStartLocation.h"
#include "Interactables/Portals/PortalCheckpointLocation.h"
#include "Interactables/Sun.h"
#include "Companions/SpiritCompanion.h"
#include "Enemies/EnemySpawner.h"

#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Components/PointLightComponent.h"
#include "Components/AudioComponent.h"
#include "NiagaraComponent.h"

#include "UObject/ConstructorHelpers.h"

ARedoInDarknessGameMode::ARedoInDarknessGameMode()
{
	PrimaryActorTick.bCanEverTick = true;

	SpawnParams.Owner = this;
	SpawnParams.bNoFail = true;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
}

void ARedoInDarknessGameMode::BeginPlay()
{
	Super::BeginPlay();

	// delayed spawn to let locations load before spawning a protal at the start of the game
	GetWorldTimerManager().SetTimer(TimerHandle_SpawnPortal, this, &ARedoInDarknessGameMode::DelayedPortalSpawn, 0.1f, false);

	GameMusic = UGameplayStatics::SpawnSound2D(GetWorld(), FirstPhaseMusic);
	GameMusic->FadeIn(5.f);

	SecondPhaseEndingMusicDelay = SecondPhaseEndingBeginningSoundWave->GetDuration();
}

void ARedoInDarknessGameMode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// updates game time
	ManageGameTime(DeltaTime);
}

void ARedoInDarknessGameMode::SpawnPortal(const FName DesiredPortalsID, const FTransform PortalsLocation)
{
	if (!PortalClass) return;
	// spawns a portal
	Portal = GetWorld()->SpawnActor<APortal>(PortalClass, PortalsLocation, SpawnParams);
	// initializes the portal data from the PortalDataTable
	Portal->InitializePortal(DesiredPortalsID);
	// sets this portal on gamemode
	Portal->DarknessGameMode = this;
}

void ARedoInDarknessGameMode::SpawnCompanion()
{
	if (!SpiritCompanionClass || !DarknessCharacter) return;

	// spawns companion 
	SpiritCompanion = GetWorld()->SpawnActor<ASpiritCompanion>(
		SpiritCompanionClass, DarknessCharacter->GetCompanionSpawnLocation(), SpawnParams);
}

void ARedoInDarknessGameMode::DespawnCompanion()
{
	if (SpiritCompanion)
	{
		SpiritCompanion->SetCompanionDetachment(true);
	}
}

void ARedoInDarknessGameMode::DelayedPortalSpawn()
{
	SpawnPortal("Portal_001", StartingPortalsTransform);
	GetWorldTimerManager().ClearTimer(TimerHandle_SpawnPortal);
}

void ARedoInDarknessGameMode::SetDaylight()
{
	// changes sun to day time
	Sun->DesiredSunRotation = Sun->DaylightSunRotation;
	Sun->bNeedsLightingAdjustment = true;
}

void ARedoInDarknessGameMode::SetNightlight()
{
	// changes sun to night time
	Sun->DesiredSunRotation = Sun->NightlightSunRotation;
	Sun->bNeedsLightingAdjustment = true;
}

void ARedoInDarknessGameMode::ChangePhaseToCheckpoint()
{
	// Broadcasts a delegate for other actors to do their stuff on phase change
	AnnouncePhaseTransition();
	// removes mesh
	Portal->PortalMesh->SetAsset(nullptr);
	// starts game time counter
	StartGameTime();
	Portal->bPendingKill = true;
	UE_LOG(LogTemp, Warning, TEXT("Starting Checkpoint Phase"));
	Portal->Destroy();
	SpawnPortal("Portal_002", CheckpointPortalsTransform);
}

void ARedoInDarknessGameMode::ChangePhaseToRedo()
{
	// Broadcasts a delegate for other actors to do their stuff on phase change
	AnnouncePhaseTransition();
	// removes mesh
	Portal->PortalMesh->SetAsset(nullptr);
	Portal->bPendingKill = true;
	// disables player movement
	DarknessCharacter->DisablePlayerInput();
	TeleportPlayer();
	// spawn teleporation effect
	UGameplayStatics::SpawnEmitterAtLocation(
		this, Portal->PortalInteractionEffect, DarknessCharacter->GetActorLocation(), DarknessCharacter->GetActorRotation());
	// spawn enemy spawner
	EnemySpawner = GetWorld()->SpawnActor<AEnemySpawner>(
		EnemySpawnerClass, DarknessCharacter->GetActorLocation(), DarknessCharacter->GetActorRotation(), SpawnParams);
	// pauses the game time timer
	PauseGameTime();

	GetWorldTimerManager().SetTimer(TimerHandle_DelayedPhasing, this, &ARedoInDarknessGameMode::FirstPhase, 4.f, false);
	
	UE_LOG(LogTemp, Warning, TEXT("Starting Redo Phase"));
	Portal->Destroy();
	SpawnPortal("Portal_003", CheckpointPortalsTransform);
}

void ARedoInDarknessGameMode::AnnouncePhaseTransition()
{
	PhaseChangedDelegate.Broadcast(true);
}

void ARedoInDarknessGameMode::PlaySecondPhaseMusic()
{
	if (GameMusic != nullptr)
	{
		GameMusic->FadeOut(1.f, 0.f);
	}
	GameMusicTwo = nullptr;
	GameMusicTwo = UGameplayStatics::SpawnSound2D(GetWorld(), SecondPhaseBeginningMusic);
	GameMusicTwo->FadeIn(0.5f);
}

void ARedoInDarknessGameMode::PlaySecondPhaseLoopMusic()
{
	if (GameMusicTwo != nullptr)
	{
		GameMusicTwo->Stop();
	}
	GameMusic = nullptr;
	GameMusic = UGameplayStatics::SpawnSound2D(GetWorld(), SecondPhaseLoopMusic);
}

void ARedoInDarknessGameMode::ChangePhaseToVictory()
{
	PauseGameTime();
	// sets suns position to day time
	SetDaylight();
	// removes portal mesh
	Portal->PortalMesh->SetAsset(nullptr);
	Portal->bPendingKill = true;
	
	if (EnemySpawner)
	{
		StopEnemies();
		EnemySpawner->Destroy();
	}
	DarknessCharacter->CustomTimeDilation = 0.f;
	DarknessCharacter->bAfterDeathCameraSpin = true;
	// makes players pet fly away
	DespawnCompanion();
	UE_LOG(LogTemp, Warning, TEXT("Game Completed"));
	Portal->Destroy();
	// changes ui for after game
	ChangeUI();

	/* change music */
	PlayVictoryMusic();
}

void ARedoInDarknessGameMode::PlayVictoryMusic()
{
	if (GameMusic != nullptr)
	{
		GameMusic->FadeOut(1.f, 0.f);
	}
	GameMusicTwo = nullptr;
	GameMusicTwo = UGameplayStatics::SpawnSound2D(GetWorld(), SecondPhaseEndingBeginningMusic);
	GameMusicTwo->FadeIn(0.5f);

	GetWorldTimerManager().SetTimer(TimerHandle_MusicDelay, this, &ARedoInDarknessGameMode::PlaySecondPhaseEndingLoopMusic,
		SecondPhaseEndingMusicDelay - 1.f, false);
}

void ARedoInDarknessGameMode::PlaySecondPhaseEndingMusic()
{
	if (GameMusic != nullptr)
	{
		GameMusic->FadeOut(1.f, 0.f);
	}
	GameMusicTwo = nullptr;
	GameMusicTwo = UGameplayStatics::SpawnSound2D(GetWorld(), SecondPhaseEndingBeginningMusic);
	GameMusicTwo->FadeIn(0.5f);

	GetWorldTimerManager().SetTimer(TimerHandle_MusicDelay, this, &ARedoInDarknessGameMode::PlaySecondPhaseEndingLoopMusic, 
		(SecondPhaseEndingMusicDelay + 18.f) * DarknessCharacter->AfterDeathTimeDialation, false);
}

void ARedoInDarknessGameMode::PlaySecondPhaseEndingLoopMusic()
{
	if (GameMusicTwo != nullptr)
	{
		GameMusicTwo->StopDelayed(0.1f);
	}
	GameMusic = nullptr;
	GameMusic = UGameplayStatics::SpawnSound2D(GetWorld(), SecondPhaseEndingLoopMusic);
	GameMusic->FadeIn(0.2f);
}

void ARedoInDarknessGameMode::ChangeUI()
{
	DarknessCharacter->bVictory = true;
	GameTime = GameTimerData.Time;
	DarknessCharacter->OpenGameFinishedScreen();
}

void ARedoInDarknessGameMode::SlowTime()
{
	// sets the time flow to TimeDialation
	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), TimeDialation);

	// restores time after 4 seconds
	GetWorldTimerManager().SetTimer(TimerHandle_TimeDialation, this, &ARedoInDarknessGameMode::RestoreTime, (4.f * TimeDialation), false);
}

void ARedoInDarknessGameMode::RestoreTime()
{
	// restores the time flow to default
	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 1.f);

	GetWorldTimerManager().ClearTimer(TimerHandle_TimeDialation);
}

void ARedoInDarknessGameMode::StopEnemies()
{
	EnemySpawner->AdjustLichTimeDialation();
}

void ARedoInDarknessGameMode::FirstPhase()
{
	GetWorldTimerManager().ClearTimer(TimerHandle_DelayedPhasing);
	SetNightlight();

	GetWorldTimerManager().SetTimer(TimerHandle_DelayedPhasing, this, &ARedoInDarknessGameMode::SecondPhase, 4.f, false);
}

void ARedoInDarknessGameMode::SecondPhase()
{
	GetWorldTimerManager().ClearTimer(TimerHandle_DelayedPhasing);

	SpawnCompanion();
}

void ARedoInDarknessGameMode::TeleportPlayer()
{
	// teleports player
	DarknessCharacter->SetActorLocation(StartingPortalsTransform.GetLocation() + PlayerTeleportLocationOffset);

	// makes player jump forward after taking portal
	DarknessCharacter->GetCharacterMovement()->Velocity = SpeedAfterTakingPortal;

	// makes player face forward
	DarknessCharacter->GetDarknessPlayerController()->SetControlRotation(StartingPortalsTransform.Rotator());
}

void ARedoInDarknessGameMode::ManageGameTime(float DeltaTime)
{
	if (GameTimerData.GameTimerState == EGameTimerState::EGTS_Ongoing)
	{
		GameTimerData.Time += DeltaTime;
	}
}

void ARedoInDarknessGameMode::StartGameTime()
{
	GameTimerData.GameTimerState = EGameTimerState::EGTS_Ongoing;
}

void ARedoInDarknessGameMode::PauseGameTime()
{
	GameTimerData.GameTimerState = EGameTimerState::EGTS_Pause;
}