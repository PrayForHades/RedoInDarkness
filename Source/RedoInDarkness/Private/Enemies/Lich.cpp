#include "Enemies/Lich.h"
#include "Enemies/LichController.h"
#include "Enemies/EnemyBlockingActor.h"
#include "Player/RedoInDarknessCharacter.h"
#include "Enemies/EnemySpawner.h"
#include "Enemies/EnemyAttacks/LichBeamEnd.h"
#include "Enemies/EnemyAttacks/LichBeamScreenShake.h"

#include "Kismet/KismetMathLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "Components/CapsuleComponent.h"
#include "Components/ArrowComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"


ALich::ALich()
{
	PrimaryActorTick.bCanEverTick = true;

	CapsuleCollision = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CapsuleCollision"));
	SetRootComponent(CapsuleCollision);

	SkeletalMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMesh"));
	SkeletalMesh->SetupAttachment(RootComponent);

	LichMovement = CreateDefaultSubobject<UFloatingPawnMovement>(TEXT("LichMovement"));

	BeamArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("BeamArm"));
	BeamArm->SetupAttachment(SkeletalMesh);
	LichBeamEndSpawnArrow = CreateDefaultSubobject<UArrowComponent>(TEXT("LichBeamEndSpawnArrow"));
	LichBeamEndSpawnArrow->SetupAttachment(BeamArm);

	BeamComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("BeamComponent"));
	BeamComponent->SetupAttachment(BeamArm);
	BeamComponent->SetVisibility(false);

	SpawnParams.Owner = this;
	SpawnParams.bNoFail = true;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
}

// Called to bind functionality to input
void ALich::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void ALich::BeginPlay()
{
	Super::BeginPlay();
	// get players character
	DarknessCharacter = Cast<ARedoInDarknessCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
	if (DarknessCharacter)
	{
		DarknessCharacter->LocationChangedDelegate.AddDynamic(this, &ALich::GetPlayersLocation);

		SetActorRotation(UKismetMathLibrary::FindLookAtRotation(GetActorLocation(), DarknessCharacter->GetActorLocation()));

		QueryParams.AddIgnoredActor(this);
		QueryParams.AddIgnoredActor(DarknessCharacter);
	}

	// get the AI controller
	LichController = Cast<ALichController>(GetController());
	
	UAnimInstance* AnimInstance = SkeletalMesh->GetAnimInstance();
	if (AnimInstance)
	{
		// set lich state to spawning
		LichState = ELichStates::ELS_Spawning;
		//UE_LOG(LogTemp, Warning, TEXT("lich spawned"));

		if (SpawnMontage)
		{
			SpawnAnimationLength = SpawnMontage->GetPlayLength();
		}
		
		FTimerHandle TimerHandle_SpawnTimer;
		// set the lich to reposition after the spawn animations length
		GetWorldTimerManager().SetTimer(TimerHandle_SpawnTimer, this, &ALich::AsignLocation, SpawnAnimationLength, false);

		// timer to constantly check for when to start repositioning
		GetWorldTimerManager().SetTimer(TimerHandle_ChangeLocation, this, &ALich::ChangeLocation, 0.1f, true);
	}

	if (CastMontage)
	{
		CastingAnimationLength = CastMontage->GetPlayLength();
	}
}

void ALich::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ALich::ChangeLocation()
{
	if (LichState == ELichStates::ELS_Attacking || LichState == ELichStates::ELS_PreparingToAttack)
	{
		if (FVector::Dist(GetActorLocation(), PlayersLocation) >= 10000.f || bAttackEnded)
		{
			bEndAttack = true;
			if (bAttackEnded)
			{
				AsignLocation();

				bEndAttack = false;
				bAttackEnded = false;
			}
		}
	}
}

void ALich::AsignLocation()
{
	LichState = ELichStates::ELS_CalculatingLocation;

	LocationToMoveTo = CalculateLocation();
	SetMoveToLocation();
}

FVector ALich::CalculateLocation()
{
	TArray<FHitResult> TraceHitResults;
	FVector RandomBeamEndLocation = UKismetMathLibrary::RandomPointInBoundingBox(Spawner->GetActorLocation(), Spawner->GetSpawnBoxBounds());

	GetWorld()->LineTraceMultiByChannel(
		TraceHitResults,
		Spawner->GetActorLocation(),
		RandomBeamEndLocation,
		ECC_WorldStatic,
		QueryParams);

	for (FHitResult& HitResult : TraceHitResults)
	{
		// check if any actor hit was a EnemyBlockingActor
		if (AEnemyBlockingActor* BlockingActor = Cast<AEnemyBlockingActor>(HitResult.GetActor()))
		{
			// if the trace start is within EnemyBlockingActor
			if (UKismetMathLibrary::IsPointInBox(HitResult.TraceStart, BlockingActor->GetActorLocation(), BlockingActor->GetBounds()))
			{
				//UE_LOG(LogTemp, Warning, TEXT("beam started within a blocker"));
				//DrawDebugLine(GetWorld(), Spawner->GetActorLocation(), RandomBeamEndLocation, FColor(255, 0, 0), true, -1, 0, 5.f);

				// get a location in front of the player and a little bit above
				return PlayersLocation + FVector(GetActorForwardVector() * 1000.f) +
					FVector(FMath::FRandRange(-400.f, 400.f), 0.f, FMath::FRandRange(200.f, 400.f));
			}
			// everything else
			else
			{
				// blocker was hit, return the location of impact
				//UE_LOG(LogTemp, Warning, TEXT("hit a blocker"));
				RandomBeamEndLocation = HitResult.ImpactPoint;
				//DrawDebugLine(GetWorld(), Spawner->GetActorLocation(), RandomBeamEndLocation, FColor(255, 0, 0), true, -1, 0, 5.f);

				FVector ForwardVector = (HitResult.ImpactPoint - HitResult.TraceStart).GetSafeNormal();
				FVector BackwardsVector = -ForwardVector;
				RandomBeamEndLocation = HitResult.ImpactPoint + BackwardsVector * 100.f;

				return RandomBeamEndLocation;
			}
		}
		// collision was hit
		else if (HitResult.bBlockingHit)
		{
			// check if the beam is within an object
			if (HitResult.TraceStart == HitResult.ImpactPoint)
			{
				UE_LOG(LogTemp, Warning, TEXT("beam started within an objects collision"));

				// get a location in front of the player and a little bit above
				return PlayersLocation + FVector(GetActorForwardVector() * 1000.f) +
					FVector(FMath::FRandRange(-400.f, 400.f), 0.f, FMath::FRandRange(200.f, 400.f));
			}
			// everything else
			else
			{
				// returns location of impact point
				//UE_LOG(LogTemp, Warning, TEXT("hit something, but not a blocker"));
				RandomBeamEndLocation = HitResult.ImpactPoint;
				//DrawDebugLine(GetWorld(), Spawner->GetActorLocation(), RandomBeamEndLocation, FColor(255, 0, 0), true, -1, 0, 5.f);

				FVector ForwardVector = (HitResult.ImpactPoint - HitResult.TraceStart).GetSafeNormal();
				FVector BackwardsVector = -ForwardVector;
				RandomBeamEndLocation = HitResult.ImpactPoint + BackwardsVector * 100.f;

				return RandomBeamEndLocation;
			}
		}
		// no collision was hit
		else if (!HitResult.bBlockingHit)
		{
			// returns beam end location
			//UE_LOG(LogTemp, Warning, TEXT("reached beam end"));
			//DrawDebugLine(GetWorld(), Spawner->GetActorLocation(), RandomBeamEndLocation, FColor(255, 0, 0), true, -1, 0, 5.f);

			FVector ForwardVector = (HitResult.TraceEnd - HitResult.TraceStart).GetSafeNormal();
			FVector BackwardsVector = -ForwardVector;
			RandomBeamEndLocation = HitResult.TraceEnd + BackwardsVector * 100.f;

			return RandomBeamEndLocation;
		}
		// everything else
		else
		{
			// something is off, redo the search
			//UE_LOG(LogTemp, Warning, TEXT("something's weird"));
			//DrawDebugLine(GetWorld(), Spawner->GetActorLocation(), RandomBeamEndLocation, FColor(255, 0, 0), true, -1, 0, 5.f);
			return CalculateLocation();
		}
	}
	// returns beam end location
	//UE_LOG(LogTemp, Warning, TEXT("did not hit anything, reached beam end"));
	//DrawDebugLine(GetWorld(), Spawner->GetActorLocation(), RandomBeamEndLocation, FColor(255, 0, 0), true, -1, 0, 5.f);

	FVector ForwardVector = (RandomBeamEndLocation - GetActorLocation()).GetSafeNormal();
	FVector BackwardsVector = -ForwardVector;
	RandomBeamEndLocation = RandomBeamEndLocation + BackwardsVector * 100.f;

	return RandomBeamEndLocation;
}

void ALich::SetMoveToLocation()
{
	//UE_LOG(LogTemp, Warning, TEXT("Lich is set to move"));
	LichState = ELichStates::ELS_Moving;
	UGameplayStatics::SpawnSoundAttached(GlideSound, RootComponent);
	MoveToLocation();
}

void ALich::PreparingToAttack()
{
	LichState = ELichStates::ELS_PreparingToAttack;
	bAttackEnded = false;
	
	GetWorldTimerManager().SetTimer(TimerHandle_CastTimer, this, &ALich::Attack, CastingAnimationLength, false);
}

void ALich::Attack()
{
	if (LichState == ELichStates::ELS_PreparingToAttack)
	{
		LichState = ELichStates::ELS_Attacking;

		LichBeamEnd = GetWorld()->SpawnActor<ALichBeamEnd>(
			LichBeamEndClass, LichBeamEndSpawnArrow->GetComponentTransform(), SpawnParams);
		LichBeamEnd->SetLich(this);
		LichBeamEnd->DelayedPlayersLocation = DelayedPlayersLocation;

		LichBeamScreenShake = GetWorld()->SpawnActor<ALichBeamScreenShake>(
			LichBeamScreenShakeClass, LichBeamEndSpawnArrow->GetComponentTransform(), SpawnParams);

		CurrentBeamWidth = StartingBeamWidth;
		BeamComponent->SetFloatParameter(FName("BeamWidth"), StartingBeamWidth);
		// start casting spell
		//UE_LOG(LogTemp, Warning, TEXT("Lich is set to attack"));

		// enable visibility with a short delay, so it can adjust the end location before it turns on
		GetWorldTimerManager().SetTimer(TimerHandle_DelayedVisibility, this, &ALich::EnableVisibility, 0.025f, false);
	}
}

void ALich::EnableVisibility()
{
	BeamComponent->SetVisibility(true);

	GetWorldTimerManager().ClearTimer(TimerHandle_DelayedVisibility);
}

FVector ALich::GetDelayedPlayersLocation()
{
	return DarknessCharacter->GetDelayedPlayersLocation();
}

void ALich::GetPlayersLocation(FTransform NewLocation)
{
	PlayersLocation = NewLocation.GetLocation();
	//UE_LOG(LogTemp, Warning, TEXT("players location - %s"), *PlayersLocation.ToString());
}