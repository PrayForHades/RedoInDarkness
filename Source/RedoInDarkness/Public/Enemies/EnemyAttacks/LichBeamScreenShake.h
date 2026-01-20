#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LichBeamScreenShake.generated.h"

UCLASS()
class REDOINDARKNESS_API ALichBeamScreenShake : public AActor
{
	GENERATED_BODY()
	
public:	

	ALichBeamScreenShake();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundBase* BeamEndSound;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundBase* BeamSound;

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
	void StartBeamEndSound();

protected:

	virtual void BeginPlay() override;

public:	

};
