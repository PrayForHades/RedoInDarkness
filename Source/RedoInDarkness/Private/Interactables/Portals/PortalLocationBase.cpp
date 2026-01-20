#include "Interactables/Portals/PortalLocationBase.h"
#include "NiagaraComponent.h"
#include "Components/BoxComponent.h"

APortalLocationBase::APortalLocationBase()
{
	CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
	RootComponent = CollisionBox;
	CollisionBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	CollisionBox->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
	CollisionBox->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn, ECollisionResponse::ECR_Overlap);
	CollisionBox->SetBoxExtent(FVector(50.f, 650.f, 800.f));

	PortalEffectComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("PortalNiagaraComponent"));
	PortalEffectComponent->SetupAttachment(RootComponent);
	PortalEffectComponent->bHiddenInGame = true;
	PortalEffectComponent->SetRelativeRotation(FRotator(-90.f, 0.f, 0.f));
}