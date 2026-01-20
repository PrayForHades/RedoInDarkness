#include "Enemies/EnemyBlockingActor.h"
#include "Components/BoxComponent.h"

AEnemyBlockingActor::AEnemyBlockingActor()
{
	PrimaryActorTick.bCanEverTick = false;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

	OverlapBox = CreateDefaultSubobject<UBoxComponent>(TEXT("OverlapBox"));
	OverlapBox->SetupAttachment(RootComponent);
}

void AEnemyBlockingActor::BeginPlay()
{
	Super::BeginPlay();
	
}

FVector AEnemyBlockingActor::GetBounds()
{
	return OverlapBox->Bounds.BoxExtent;
}
