#include "Interactables/Portal.h"
#include "Player/RedoInDarknessCharacter.h"
#include "GameModes/RedoInDarknessGameMode.h"
#include "Data/PortalDataStructs.h"

#include "NiagaraComponent.h"
#include "Components/BoxComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "Sound/SoundCue.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"

// Sets default values
APortal::APortal()
{
	PrimaryActorTick.bCanEverTick = false;

	CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
	RootComponent = CollisionBox;
	CollisionBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	CollisionBox->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
	CollisionBox->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn, ECollisionResponse::ECR_Overlap);
	CollisionBox->SetBoxExtent(FVector(50.f, 650.f, 800.f));

	PortalMesh = CreateDefaultSubobject<UNiagaraComponent>(TEXT("Portal Mesh"));
	PortalMesh->SetupAttachment(RootComponent);
	PortalMesh->SetRelativeRotation(FRotator(-90.f, 0.f, 0.f));
	PortalMesh->SetAllowScalability(false);
}

void APortal::BeginPlay()
{
	Super::BeginPlay();
	
	CollisionBox->OnComponentBeginOverlap.AddDynamic(this, &APortal::OnBoxOverlap);
}

void APortal::InitializePortal(const FName DesiredPortalID)
{
	// if PortalDataTable is not valid, return nothing
	if (!PortalDataTable) return;
	// if the DesiredPortalID is not matchming any ID's from the PortalDataTable, return nothing
	if (PortalDataTable->FindRow<FPortalData>(DesiredPortalID, DesiredPortalID.ToString()) == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("the DesiredPortalID '%s' does not exist, check the data table for references"), *DesiredPortalID.ToString());
		return;
	}

	const FPortalData* PortalData = PortalDataTable->FindRow<FPortalData>(DesiredPortalID, DesiredPortalID.ToString());
	
	PortalMesh->SetAsset(PortalData->PortalAssetData.PortalMesh);
	PortalInteractionEffect = PortalData->PortalAssetData.PortalInteractionEffect;
	PortalInteractionSound = PortalData->PortalAssetData.PortalInteractionSound;
	PortalSound = PortalData->PortalAssetData.PortalSound;
	PortalState = PortalData->PortalState;
}

void APortal::OnBoxOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	DarknessCharacter = Cast<ARedoInDarknessCharacter>(OtherActor);

	// if Character, GameMode PortalMesh are not set or the portal is already set to be destroyed, return
	if (!DarknessCharacter || !DarknessGameMode || !PortalMesh || bPendingKill) return;

	switch (PortalState)
	{
	case EPortalState::EPS_Start :

		DarknessGameMode->ChangePhaseToCheckpoint();
		SpawnInteractionSound();
		break;

	case EPortalState::EPS_Checkpoint :
		
		DarknessGameMode->ChangePhaseToRedo();
		SpawnInteractionSound();
		break;

	case EPortalState::EPS_Finish :

		DarknessGameMode->ChangePhaseToVictory();
		break;
	}
}

void APortal::SpawnInteractionSound()
{
	if (PortalInteractionSound)
	{
		UGameplayStatics::SpawnSoundAttached(PortalInteractionSound, DarknessCharacter->GetMesh());
	}
}