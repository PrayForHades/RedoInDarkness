#include "Pickups/SpeedPickup.h"
#include "Player/RedoInDarknessCharacter.h"
#include "Components/BuffComponent.h"

ASpeedPickup::ASpeedPickup()
{

}

void ASpeedPickup::OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	Super::OnSphereOverlap(OverlappedComponent, OtherActor, OtherComp, OtherBodyIndex, bFromSweep, SweepResult);

	ARedoInDarknessCharacter* DarknessCharacter = Cast<ARedoInDarknessCharacter>(OtherActor);
	if (DarknessCharacter)
	{
		UBuffComponent* Buff = DarknessCharacter->GetBuff();
		if (Buff)
		{
			// buffs players speed
			Buff->BuffAcceleration(SpeedAccelerationBuff, SpeedBuffTime);
		}
	}

	Destroy();
}
