#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "LichAnimInstance.generated.h"

class ALich;

UCLASS()
class REDOINDARKNESS_API ULichAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
	
public:

	UFUNCTION(BlueprintCallable)
	void UpdateAnimationProperties(float DeltaTime);

protected:

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float Speed;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	ALich* Lich;
};
