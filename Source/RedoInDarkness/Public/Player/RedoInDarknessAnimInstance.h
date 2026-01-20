#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "RedoInDarknessAnimInstance.generated.h"

UCLASS()
class REDOINDARKNESS_API URedoInDarknessAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
	
public:

	virtual void NativeInitializeAnimation() override;

protected:



public:


};
