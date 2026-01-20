#include "Player/RedoInDarknessCharacter.h"
#include "Player/RedoInDarknessPlayerController.h"
#include "GameModes/RedoInDarknessGameMode.h"
#include "Interactables/Sun.h"
#include "Interactables/Portal.h"
#include "Components/CombatComponent.h"
#include "Components/BuffComponent.h"
#include "Components/CameraShakeComponent.h"
#include "Enemies/EnemyBlockingActor.h"
#include "Enemies/EnemySpawner.h"
#include "Enemies/EnemyAttacks/LichBeamScreenShake.h"

#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/SpringArmComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Camera/CameraComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SphereComponent.h"
#include "Components/InputComponent.h"
#include "Components/SceneComponent.h"
#include "Components/BoxComponent.h"
#include "MotionTrajectory/Public/CharacterTrajectoryComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Math/UnrealMathUtility.h"

// ARedoInDarknessCharacter
ARedoInDarknessCharacter::ARedoInDarknessCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	GetMesh()->ClothTickFunction.bTickEvenWhenPaused = 0;

	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
		
	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = true;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true; // Character moves in the direction of input...	
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f); // ...at this rotation rate

	// Note: For faster iteration times these variables, and many more, can be tweaked in the Character Blueprint
	// instead of recompiling to adjust them
	GetCharacterMovement()->JumpZVelocity = 750.f;
	GetCharacterMovement()->AirControl = 1.f;
	GetCharacterMovement()->MaxWalkSpeed = 1000.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 5000.f;
	GetCharacterMovement()->MaxAcceleration = 800.f;

	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(GetMesh());
	CameraBoom->TargetArmLength = 500.0f; // The camera follows at this distance behind the character	
	CameraBoom->bUsePawnControlRotation = true; // Rotate the arm based on the controller
	CameraBoom->bEnableCameraLag = true;

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName); // Attach the camera to the end of the boom and let the boom adjust to match the controller orientation
	FollowCamera->bUsePawnControlRotation = false; // Camera does not rotate relative to arm

	CompanionSpot = CreateDefaultSubobject<USpringArmComponent>(TEXT("CompanionSpot"));
	CompanionSpot->SetupAttachment(GetMesh());

	EnemyBlockerSpot = CreateDefaultSubobject<USpringArmComponent>(TEXT("EnemyBlockerSpot"));
	EnemyBlockerSpot->SetupAttachment(GetMesh());

	ScreenShakeCollisionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("ScreenShakeCollisionSphere"));
	ScreenShakeCollisionSphere->SetupAttachment(GetMesh());
	ScreenShakeCollisionSphere->InitSphereRadius(500.f);

	// Combat component
	Combat = CreateDefaultSubobject<UCombatComponent>(TEXT("Combat"));

	// Buff component
	Buff = CreateDefaultSubobject<UBuffComponent>(TEXT("BuffComponent"));
}

void ARedoInDarknessCharacter::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	if (Combat)
	{
		// sets this characters reference on the component
		Combat->DarknessCharacter = this;
	}
	if (Buff)
	{
		// sets this characters reference on the component
		Buff->DarknessCharacter = this;
		// sets initial speed on the buff component
		Buff->SetInitialAcceleration(GetCharacterMovement()->GetMaxAcceleration());
	}
}

void ARedoInDarknessCharacter::EnablePlayerInput()
{
	if (!DarknessPlayerController) return;

	// enabled movement
	DarknessPlayerController->ResetIgnoreMoveInput();
	DarknessPlayerController->ResetIgnoreLookInput();
}

void ARedoInDarknessCharacter::DisablePlayerInput()
{
	if (!DarknessPlayerController) return;

	// disabled movement
	DarknessPlayerController->SetIgnoreMoveInput(true);
	DarknessPlayerController->SetIgnoreLookInput(true);
}

// Input
void ARedoInDarknessCharacter::SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent)
{
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent)) {
		
		//Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Triggered, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		//Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ARedoInDarknessCharacter::Move);

		//Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ARedoInDarknessCharacter::Look);

		//Looking
		EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Triggered, this, &ARedoInDarknessCharacter::Interact);
	}
}

void ARedoInDarknessCharacter::BeginPlay()
{
	// Call the base class  
	Super::BeginPlay();

	AutoPossessPlayer = EAutoReceiveInput::Player0;
	AutoReceiveInput = EAutoReceiveInput::Player0;

	//Add Input Mapping Context
	DarknessPlayerController = Cast<ARedoInDarknessPlayerController>(Controller);
	if (DarknessPlayerController)
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(DarknessPlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DarknessMappingContext, 0);
		}
	}

	DarknessGameMode = Cast<ARedoInDarknessGameMode>(UGameplayStatics::GetGameMode(this));
	if (DarknessGameMode)
	{
		DarknessGameMode->SetCharacter(this);
	}
	DarknessPlayerController = Cast<ARedoInDarknessPlayerController>(Controller);

	// timer for the delegate to announce players location
	GetWorldTimerManager().SetTimer(TimerHandle_LocationDelegateTimer, this, &ARedoInDarknessCharacter::ScreamLocation, 0.5f, true);
	// timer to constantly check if the mouse settings changed
	GetWorldTimerManager().SetTimer(TimerHandle_MouseSettings, this, &ARedoInDarknessCharacter::ChangeMouseSettings, 0.5f, true);

	ScreenShakeCollisionSphere->OnComponentBeginOverlap.AddDynamic(this, &ARedoInDarknessCharacter::OnScreenShakeSphereBeginOverlap);
	ScreenShakeCollisionSphere->OnComponentEndOverlap.AddDynamic(this, &ARedoInDarknessCharacter::OnScreenShakeSphereEndOverlap);
}

void ARedoInDarknessCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// keep track of player speed
	FVector Velocity{ GetVelocity() };
	Velocity.Z = 0;
	Speed = Velocity.Size();

	// update HUD
	UpdateHUDSpeed();
	UpdateHUDTime();

	// adjust variables based on speed
	ChangeAccelerationBasedOnSpeed();
	ChangeJumpVelocityBasedOnSpeed();
	ChangeFieldOfViewBasedOnSpeed(DeltaTime);

	// spin after dying
	AfterDeathCameraSpin(DeltaTime);
}

void ARedoInDarknessCharacter::ChangeMouseSettings()
{
	ChangeMouseSensitivity();
	ChangeInvertedLook();
}

void ARedoInDarknessCharacter::SpawnEnemyBlocker()
{
	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;
	SpawnParams.bNoFail = true;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	// spawns the blocker
	AEnemyBlockingActor* EnemyBlocker = GetWorld()->SpawnActor<AEnemyBlockingActor>(
		EnemyBlockingActorClass, GetActorTransform(), SpawnParams);
	
	if (EnemyBlocker)
	{
		// set the size of the blocker
		EnemyBlocker->OverlapBox->SetBoxExtent(FVector(300.f, 300.f, 300.f));

		// attach the blocker to the BlockingActorSpot socket on the player
		EnemyBlocker->AttachToComponent(EnemyBlockerSpot, FAttachmentTransformRules::SnapToTargetNotIncludingScale);
	}
}

void ARedoInDarknessCharacter::Death()
{
	if (bDying) return;

	bDying = true;
	// sets health to 0 and on the HUD
	Health = 0.f;
	UpdateHUDHealth();

	CameraBoom->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);

	// changes mesh collision
	GetMesh()->SetCollisionObjectType(ECollisionChannel::ECC_PhysicsBody);
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::PhysicsOnly);
	GetMesh()->SetSimulatePhysics(true);
	
	// disables movement
	GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_Flying);
	GetCharacterMovement()->StopMovementImmediately();
	GetCharacterMovement()->DisableMovement();

	// start timer for what to do after dying
	GetWorldTimerManager().SetTimer(TimerHandle_AfterDeath, this, &ARedoInDarknessCharacter::AfterDeath, 1.f, false);

	// open game finished menu
	OpenGameFinishedScreen();

	// play ending music
	DarknessGameMode->PlaySecondPhaseEndingMusic();
}

void ARedoInDarknessCharacter::AfterDeath()
{
	// changes the speed of time in the game
	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), AfterDeathTimeDialation);

	// enabled camera spin
	bAfterDeathCameraSpin = true;
}

void ARedoInDarknessCharacter::AfterDeathCameraSpin(float DeltaTime)
{
	if (!bAfterDeathCameraSpin || !Controller) return;

	CameraBoom->SocketOffset = UKismetMathLibrary::VInterpTo(CameraBoom->SocketOffset, FVector(0.f, 0.f, 250.f), DeltaTime, 4.f / AfterDeathTimeDialation);
	FollowCamera->SetRelativeRotation(UKismetMathLibrary::RInterpTo(FollowCamera->GetRelativeRotation(), FRotator(-45.f, 0.f, 0.f), DeltaTime, 4.f / AfterDeathTimeDialation));

	// makes the camera spin
	AddControllerYawInput(0.1f);
}

void ARedoInDarknessCharacter::ScreamLocation()
{
	LocationChangedDelegate.Broadcast(GetActorTransform());
	AddLocationLag();
}

void ARedoInDarknessCharacter::ChangeFieldOfViewBasedOnSpeed(float DeltaTime)
{
	// changes field of view based on speed and other variables and calculations
	FollowCamera->FieldOfView = FMath::FInterpTo(FollowCamera->FieldOfView,
		FMath::Clamp(Speed * FOVAdjustment, 70.f, 110.f), DeltaTime, 0.5f);
}

void ARedoInDarknessCharacter::ChangeJumpVelocityBasedOnSpeed()
{
	// changes jump height based on speed and other variables and calculations
	GetCharacterMovement()->JumpZVelocity = FMath::Clamp(Speed * JumpZVelocityAdjustment, MinJumpVelocity, MaxJumpVelocity);
}

void ARedoInDarknessCharacter::ChangeAccelerationBasedOnSpeed()
{
	// changes players movement acceleration based on speed
	if (Speed < 400.f)
	{
		ChangeAcceleration(1000.f);
	}
	else if (Speed >= 400.f && Speed < 500.f)
	{
		ChangeAcceleration(750.f);
	}
	else if (Speed >= 500.f && Speed < 600.f)
	{
		ChangeAcceleration(500.f);
	}
	else if (Speed >= 600.f && Speed <= 800.f)
	{
		ChangeAcceleration(250.f);
	}
	else if (Speed > 800.f)
	{
		ChangeAcceleration(150.f);
	}
}

void ARedoInDarknessCharacter::ChangeAcceleration(float Acceleration)
{
	if (!bAccelerationBuffEnabled)
	{
		GetCharacterMovement()->MaxAcceleration = Acceleration;
	}
}

void ARedoInDarknessCharacter::UpdateHUDSpeed()
{
	// if DarknessPlayerController is nullptr, cast to it, if not, set it to itself
	DarknessPlayerController = DarknessPlayerController == nullptr ? Cast<ARedoInDarknessPlayerController>(Controller) : DarknessPlayerController;

	if (DarknessPlayerController)
	{
		// sets speed on the HUD
		DarknessPlayerController->SetHUDSpeed(Speed);
	}
}

void ARedoInDarknessCharacter::UpdateHUDHealth()
{
	// if DarknessPlayerController is nullptr, cast to it, if not, set it to itself
	DarknessPlayerController = DarknessPlayerController == nullptr ? Cast<ARedoInDarknessPlayerController>(Controller) : DarknessPlayerController;
	if (DarknessPlayerController)
	{
		// sets health on the HUD
		DarknessPlayerController->SetHUDHealth(Health, MaxHealth);
	}
}

void ARedoInDarknessCharacter::UpdateHUDTime()
{
	// if DarknessPlayerController is nullptr, cast to it, if not, set it to itself
	DarknessPlayerController = DarknessPlayerController == nullptr ? Cast<ARedoInDarknessPlayerController>(Controller) : DarknessPlayerController;

	if (DarknessPlayerController)
	{
		// sets time on the HUD
		DarknessPlayerController->SetHUDTime(DarknessGameMode->GameTimerData.Time);
	}
}

void ARedoInDarknessCharacter::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// find out which way is forward
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// get forward vector
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	
		// get right vector 
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// add movement 
		AddMovementInput(ForwardDirection, MovementVector.Y);
		AddMovementInput(RightDirection, MovementVector.X);
	}
}

void ARedoInDarknessCharacter::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (!Controller) return;
	if (!bInvertedLook)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(LookAxisVector.X * MouseSensitivity);
		AddControllerPitchInput(LookAxisVector.Y * MouseSensitivity);
	}
	else if (bInvertedLook)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput((LookAxisVector.X * MouseSensitivity) * -1);
		AddControllerPitchInput((LookAxisVector.Y * MouseSensitivity) * -1);
	}
}

void ARedoInDarknessCharacter::Interact()
{
	// if DarknessPlayerController is nullptr, cast to it, if not, set it to itself
	DarknessPlayerController = DarknessPlayerController == nullptr ? Cast<ARedoInDarknessPlayerController>(Controller) : DarknessPlayerController;

	// interacts

	/*
	if (Spawner)
	{
		Spawner->SpawnEnemy();
	}
	*/
}

const FTransform ARedoInDarknessCharacter::GetCompanionSpawnLocation()
{
	// creates a custom FVector
	FVector CompanionSpawnOffsetLocation;
	CompanionSpawnOffsetLocation.X = FMath::FRandRange(-4000.f, 4000.f);
	CompanionSpawnOffsetLocation.Y = FMath::FRandRange(-4000.f, 4000.f);
	CompanionSpawnOffsetLocation.Z = 4000.f;

	// sets spawn offset with the vector created above
	CompanionSpawnOffset = FTransform(FVector(CompanionSpawnOffsetLocation));
	// returns socket location + the offset
	return CompanionSpot->GetSocketTransform("CompanionSpot") + CompanionSpawnOffset;
}

void ARedoInDarknessCharacter::AddLocationLag()
{
	if (LocationHistory.Num() <= 1)
	{
		FLocationPackage ThisFrame;
		SaveLocationPackage(ThisFrame);
		LocationHistory.AddHead(ThisFrame);
	}
	else
	{
		float TimeHistory = LocationHistory.GetHead()->GetValue().Time - LocationHistory.GetTail()->GetValue().Time;
		if (TimeHistory > MaxTimeRecorded)
		{
			LocationHistory.RemoveNode(LocationHistory.GetTail());
			TimeHistory = LocationHistory.GetHead()->GetValue().Time - LocationHistory.GetTail()->GetValue().Time;
		}
		FLocationPackage ThisFrame;
		SaveLocationPackage(ThisFrame);
		LocationHistory.AddHead(ThisFrame);
	}
}

void ARedoInDarknessCharacter::SaveLocationPackage(FLocationPackage& Package)
{
	Package.Time = GetWorld()->GetTimeSeconds();
	Package.Location = GetActorLocation();
}

void ARedoInDarknessCharacter::OnScreenShakeSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	ALichBeamScreenShake* OverlappedLichBeam = Cast<ALichBeamScreenShake>(OtherActor);
	if (OverlappedLichBeam)
	{
		LichBeamScreenShakeArray.Push(OverlappedLichBeam);
		DarknessPlayerController->ClientStartCameraShake(CameraShakeComponent);
	}
}

void ARedoInDarknessCharacter::OnScreenShakeSphereEndOverlap(UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	ALichBeamScreenShake* OverlappedLichBeam = Cast<ALichBeamScreenShake>(OtherActor);

	if (OverlappedLichBeam)
	{
		UE_LOG(LogTemp, Warning, TEXT("lich beam left area"));
		LichBeamScreenShakeArray.Remove(OverlappedLichBeam);
		if (LichBeamScreenShakeArray.IsEmpty())
		{
			DarknessPlayerController->ClientStopCameraShake(CameraShakeComponent, false);
		}
	}
}

FVector ARedoInDarknessCharacter::GetDelayedPlayersLocation()
{
	return LocationHistory.GetTail()->GetValue().Location;
}