#include "Pickups/HealthPickup.h"
#include "Player/RedoInDarknessCharacter.h"
#include "Components/BuffComponent.h"

AHealthPickup::AHealthPickup()
{

}

void AHealthPickup::OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	Super::OnSphereOverlap(OverlappedComponent, OtherActor, OtherComp, OtherBodyIndex, bFromSweep, SweepResult);

	ARedoInDarknessCharacter* DarknessCharacter = Cast<ARedoInDarknessCharacter>(OtherActor);
	if (DarknessCharacter)
	{
		UBuffComponent* Buff = DarknessCharacter->GetBuff();
		if (Buff)
		{
			// heals the player
			Buff->Heal(HealAmount, HealingTime);
		}
	}

	Destroy();
}
