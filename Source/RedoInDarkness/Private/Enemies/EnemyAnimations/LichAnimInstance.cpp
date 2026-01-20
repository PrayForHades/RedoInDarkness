#include "Enemies/EnemyAnimations/LichAnimInstance.h"
#include "Enemies/Lich.h"

void ULichAnimInstance::UpdateAnimationProperties(float DeltaTime)
{
	if (!Lich)
	{
		Lich = Cast<ALich>(TryGetPawnOwner());
	}

	if (Lich)
	{
		FVector Velocity{ Lich->GetVelocity() };
		Velocity.Z = 0.f;
		Speed = Velocity.Size();
	}

}