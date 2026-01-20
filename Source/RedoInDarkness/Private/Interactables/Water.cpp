#include "Interactables/Water.h"
#include "Player/RedoInDarknessCharacter.h"

#include "Components/BoxComponent.h"
#include "Kismet/GameplayStatics.h"


AWater::AWater()
{
	PrimaryActorTick.bCanEverTick = false;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

	OverlapBox = CreateDefaultSubobject<UBoxComponent>(TEXT("OverlapBox"));
	OverlapBox->SetupAttachment(RootComponent);
	OverlapBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	OverlapBox->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
	OverlapBox->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn, ECollisionResponse::ECR_Overlap);

	WaterMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WaterMesh"));
	WaterMesh->SetupAttachment(RootComponent);
	WaterMesh->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
	WaterMesh->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn, ECollisionResponse::ECR_Ignore);
}

void AWater::BeginPlay()
{
	Super::BeginPlay();

	OverlapBox->OnComponentBeginOverlap.AddDynamic(this, &AWater::OnBoxOverlap);
	OverlapBox->OnComponentEndOverlap.AddDynamic(this, &AWater::OnBoxOverlapEnd);
}

void AWater::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AWater::OnBoxOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	bOverlappingPlayer = true;

	if (bOverlappingPlayer)
	{
		// checks if DarknessCharacter is nullptr, if it is, cast to it, if not, set to itself
		DarknessCharacter = DarknessCharacter == nullptr ? Cast<ARedoInDarknessCharacter>(OtherActor) : DarknessCharacter;
		// checks if player is fast enough to run on water
		IsPlayerFastEnough();
	}
}

void AWater::OnBoxOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	// prepares the player to be able to walk on water again
	bOverlappingPlayer = false;
	bTooSlow = false;
	DarknessCharacter = nullptr;
	GetWorldTimerManager().ClearTimer(TimerHandle_WaterOverlapTimer);
}

void AWater::IsPlayerFastEnough()
{
	if (!DarknessCharacter || !bOverlappingPlayer || bTooSlow) return;

	// checks if players speed is high enough to run on water
	if (DarknessCharacter->GetSpeed() >= DarknessCharacter->SpeedForRunningOnWater)
	{
		// make the mesh collision not let the player through
		WaterMesh->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn, ECollisionResponse::ECR_Block);
		bTooSlow = false;
	}
	else 
	{
		// make player fall through the mesh
		WaterMesh->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn, ECollisionResponse::ECR_Ignore);
		bTooSlow = true;
	}

	// reset timers to check again in 0.1 seconds
	GetWorldTimerManager().ClearTimer(TimerHandle_WaterOverlapTimer);
	GetWorldTimerManager().SetTimer(TimerHandle_WaterOverlapTimer, this, &AWater::IsPlayerFastEnough, 0.1f, false);
}