#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LichBeamEnd.generated.h"

class ALich;

UCLASS()
class REDOINDARKNESS_API ALichBeamEnd : public AActor
{
	GENERATED_BODY()
	
public:	

	ALichBeamEnd();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector DelayedPlayersLocation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector PlayersLocation;

protected:

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bBeamReachedFirstPhase = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bBeamReachedSecondPhase = false;

	UPROPERTY()
	float FirstPhaseInterpSpeed = 2.f;
	UPROPERTY()
	float SecondPhaseInterpSpeed = 3.f;
	UPROPERTY()
	float ThirdPhaseInterpSpeed = 700.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	ALich* Lich;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

public:	

	void SetLich(ALich* LichRef) { Lich = LichRef; }

};
