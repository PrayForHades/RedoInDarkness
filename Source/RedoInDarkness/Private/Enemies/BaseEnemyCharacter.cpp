#include "Enemies/BaseEnemyCharacter.h"

ABaseEnemyCharacter::ABaseEnemyCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

}

void ABaseEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

void ABaseEnemyCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}