#include "Companions/SpiritCompanion.h"
#include "GameModes/RedoInDarknessGameMode.h"
#include "Player/RedoInDarknessCharacter.h"

#include "Components/StaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/SpringArmComponent.h"

ASpiritCompanion::ASpiritCompanion()
{
	PrimaryActorTick.bCanEverTick = true;

	SpiritCompanionMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SpiritCompanionMesh"));
	RootComponent = SpiritCompanionMesh;
	SpiritCompanionMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	SpiritCompanionMesh->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);

	SpiritLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("SpiritLight"));
	SpiritLight->SetupAttachment(RootComponent);
	SpiritLight->AttenuationRadius = 3500.f;
	SpiritLight->CastShadows = 0;
	SpiritLight->Intensity = 100000.f;
	SpiritLight->SetMobility(EComponentMobility::Movable);
}

void ASpiritCompanion::BeginPlay()
{
	Super::BeginPlay();
	
	DarknessGameMode = Cast<ARedoInDarknessGameMode>(UGameplayStatics::GetGameMode(this));
	if (DarknessGameMode)
	{
		DarknessGameMode->SetCompanion(this);
		if (DarknessGameMode->GetDarknessCharacter())
		{
			DarknessCharacter = DarknessGameMode->GetDarknessCharacter();

			bCompanionNeedsAttaching = true;
		}
	}
}

void ASpiritCompanion::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	RunningTime += DeltaTime;

	// keeps the companion moving up and down
	LerpCompanion(DeltaTime);
}

void ASpiritCompanion::LerpCompanion(float DeltaTime)
{
	AttachCompanionToPlayer(DeltaTime);
	DetachCompanionFromPlayer(DeltaTime);
}

void ASpiritCompanion::AttachCompanionToPlayer(float DeltaTime)
{
	if (DarknessGameMode && DarknessGameMode->bPausePetMovement) return;

	if (bCompanionNeedsAttaching)
	{
		if (!bSecondPhasePlaying)
		{
			bSecondPhasePlaying = true;
			DarknessGameMode->PlaySecondPhaseMusic();
		}
		// creates location where to land
		FVector CompanionSpot = DarknessCharacter->GetCompanionSpot()->GetSocketLocation("CompanionSpot");
		
		// makes the companion lerp till it reaches the location
		SetActorLocation(FMath::Lerp(GetActorLocation(), CompanionSpot, TimeElapsed / TimeTillAttachment));

		// checks if actors location is close enough to CompanionSpot
		if (GetActorLocation().Equals(CompanionSpot, AttachmentDistance))
		{
			// attaches companion to the players socket
			AttachToComponent(DarknessCharacter->GetCompanionSpot(), FAttachmentTransformRules::SnapToTargetNotIncludingScale);
			bCompanionNeedsAttaching = false;

			// enables player movement
			DarknessCharacter->EnablePlayerInput();
			// start game timer
			DarknessGameMode->StartGameTime();

			DarknessGameMode->PlaySecondPhaseLoopMusic();
		}

		TimeElapsed += DeltaTime;
	}
	else
	{
		// move up and down
		AddActorWorldOffset(FVector(0.f, 0.f, TransformedSin()));
	}
}

void ASpiritCompanion::DetachCompanionFromPlayer(float DeltaTime)
{
	if (bCompanionNeedsDetaching)
	{
		if (!DarknessGameMode) return;
		DarknessGameMode->bPausePetMovement = true;
		// detaches companion from player
		DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
		// creates a location for where to fly to
		FVector DetachLocation = DarknessCharacter->GetActorLocation() + FVector(0.f, 0.f, 4000.f);
		// interps from the current location to the one created above
		SetActorLocation(FMath::VInterpTo(GetActorLocation(), DetachLocation, DeltaTime, DetachmentSpeed));
		
		// checks if the actor is close enough to DetachLocation
		if (GetActorLocation().Equals(DetachLocation, 400.f))
		{
			DestroyCompanion();
		}
	}
}

void ASpiritCompanion::DestroyCompanion()
{
	bCompanionNeedsDetaching = false;
	Destroy();
}

float ASpiritCompanion::TransformedSin()
{
	return Amplitude * FMath::Sin(RunningTime * TimeConstant);
}
