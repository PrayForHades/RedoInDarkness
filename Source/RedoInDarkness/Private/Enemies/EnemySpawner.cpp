#include "Enemies/EnemySpawner.h"
#include "Enemies/EnemyBlockingActor.h"
#include "Player/RedoInDarknessCharacter.h"
#include "Enemies/Lich.h"
#include "Enemies/EnemyAttacks/LichBeamEnd.h"

#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/KismetMathLibrary.h"
#include "Components/BoxComponent.h"

AEnemySpawner::AEnemySpawner()
{
	PrimaryActorTick.bCanEverTick = false;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

	SpawnBox = CreateDefaultSubobject<UBoxComponent>(TEXT("SpawnBox"));
	SpawnBox->SetupAttachment(RootComponent);
	SpawnBox->SetBoxExtent(FVector(2000.f, 2000.f, 500.f));

	SpawnParams.Owner = this;
	SpawnParams.bNoFail = true;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
}

void AEnemySpawner::BeginPlay()
{
	Super::BeginPlay();

	// get character
	DarknessCharacter = Cast<ARedoInDarknessCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
	if (DarknessCharacter)
	{
		SetActorLocation(DarknessCharacter->GetActorLocation() + FVector(0.f, 0.f, 1250.f));
		DarknessCharacter->SetSpawner(this);
		// bind delegate, when called, teleport to players location
		DarknessCharacter->LocationChangedDelegate.AddDynamic(this, &AEnemySpawner::ChangeLocation);
	}

	GetWorldTimerManager().SetTimer(TimerHandle_SpawnLocationFinder, this, &AEnemySpawner::SpawnEnemy, TimeForEnemySpawning, true);
}

void AEnemySpawner::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AEnemySpawner::ChangeLocation(FTransform NewLocation)
{
	PlayersLocation = NewLocation;
	SetActorRotation(NewLocation.GetRotation());
	SetActorLocation(NewLocation.GetLocation() + FVector(GetActorForwardVector() * DistanceX) + FVector(0.f, 0.f, DistanceY));
}

void AEnemySpawner::SpawnEnemy()
{
	const FVector SpawnLocation = FindEnemySpawnLocation() + FVector(0.f, 0.f, 100.f);
	const FRotator SpawnRotation;
	const FVector SpawnScale{1.f, 1.f, 1.f};
	const FTransform SpawnTransform{ SpawnRotation, SpawnLocation, SpawnScale };

	ALich* Lich = GetWorld()->SpawnActor<ALich>(
		LichClass, SpawnTransform, SpawnParams);
	Lich->SetSpawner(this);
	LichArray.Add(Lich);
}

void AEnemySpawner::AdjustLichTimeDialation()
{
	if (LichArray.Num() < 0) return;

	for (ALich* Lich : LichArray)
	{
		Lich->CustomTimeDilation = 0.f;
		if (Lich->GetLichBeamEnd() != nullptr)
		{
			Lich->GetLichBeamEnd()->CustomTimeDilation = 0.f;
		}
	}
}

FVector AEnemySpawner::FindEnemySpawnLocation()
{	
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);
	TArray<FHitResult> TraceHitResults;
	FVector BeamEndLocation = UKismetMathLibrary::RandomPointInBoundingBox(GetActorLocation(), SpawnBox->Bounds.BoxExtent);

	GetWorld()->LineTraceMultiByChannel(
		TraceHitResults, 
		GetActorLocation(),
		BeamEndLocation,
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
				//DrawDebugLine(GetWorld(), GetActorLocation(), BeamEndLocation, FColor(255, 0, 0), true, -1, 0, 5.f);
			
				// get a location in front of the player and a little bit above
				return PlayersLocation.GetLocation() + FVector(GetActorForwardVector() * 1000.f) +
					FVector(FMath::FRandRange(-400.f, 400.f), 0.f, FMath::FRandRange(200.f, 400.f));
			}
			// everything else
			else
			{
				// blocker was hit, return the location of impact
				//UE_LOG(LogTemp, Warning, TEXT("hit a blocker"));
				//DrawDebugLine(GetWorld(), GetActorLocation(), HitResult.ImpactPoint, FColor(255, 0, 0), true, -1, 0, 5.f);

				FVector ForwardVector = (HitResult.ImpactPoint - HitResult.TraceStart).GetSafeNormal();
				FVector BackwardsVector = -ForwardVector;
				BeamEndLocation = HitResult.ImpactPoint + BackwardsVector * 100.f;

				return BeamEndLocation;
			}
		}
		// collision was hit
		else if (HitResult.bBlockingHit)
		{
			// check if the beam is within an object
			if (HitResult.TraceStart == HitResult.ImpactPoint)
			{
				//UE_LOG(LogTemp, Warning, TEXT("beam started within an objects collision"));
				
				// get a location in front of the player and a little bit above
				return PlayersLocation.GetLocation() + FVector(GetActorForwardVector() * 1000.f) + 
					FVector(FMath::FRandRange(-400.f, 400.f), 0.f, FMath::FRandRange(200.f, 400.f));
			}
			// everything else
			else
			{
				// returns location of impact point
				//UE_LOG(LogTemp, Warning, TEXT("hit something, but not a blocker"));

				//DrawDebugLine(GetWorld(), GetActorLocation(), HitResult.ImpactPoint, FColor(255, 0, 0), true, -1, 0, 5.f);

				FVector ForwardVector = (HitResult.ImpactPoint - HitResult.TraceStart).GetSafeNormal();
				FVector BackwardsVector = -ForwardVector;
				BeamEndLocation = HitResult.ImpactPoint + BackwardsVector * 100.f;

				return BeamEndLocation;
			}
		}
		// no collision was hit
		else if (!HitResult.bBlockingHit)
		{
			// returns beam end location
			//UE_LOG(LogTemp, Warning, TEXT("reached beam end"));
			//DrawDebugLine(GetWorld(), GetActorLocation(), BeamEndLocation, FColor(255, 0, 0), true, -1, 0, 5.f);

			FVector ForwardVector = (HitResult.TraceEnd - HitResult.TraceStart).GetSafeNormal();
			FVector BackwardsVector = -ForwardVector;
			BeamEndLocation = HitResult.TraceEnd + BackwardsVector * 100.f;
			
			return BeamEndLocation;
		}
		// everything else
		else
		{
			// something is off, redo the search
			//UE_LOG(LogTemp, Warning, TEXT("something's weird"));
			//DrawDebugLine(GetWorld(), GetActorLocation(), BeamEndLocation, FColor(255, 0, 0), true, -1, 0, 5.f);
			return FindEnemySpawnLocation();
		}
	}
	// returns beam end location
	//UE_LOG(LogTemp, Warning, TEXT("did not hit anything, reached beam end"));
	//DrawDebugLine(GetWorld(), GetActorLocation(), BeamEndLocation, FColor(255, 0, 0), true, -1, 0, 5.f);

	FVector ForwardVector = (BeamEndLocation - GetActorLocation()).GetSafeNormal();
	FVector BackwardsVector = -ForwardVector;
	BeamEndLocation = BeamEndLocation + BackwardsVector * 100.f;
	
	return BeamEndLocation;
}

FVector AEnemySpawner::GetSpawnBoxBounds()
{
	return SpawnBox->Bounds.BoxExtent;
}
