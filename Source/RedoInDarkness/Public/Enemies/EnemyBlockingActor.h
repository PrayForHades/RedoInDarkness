#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EnemyBlockingActor.generated.h"

class UBoxComponent;

UCLASS()
class REDOINDARKNESS_API AEnemyBlockingActor : public AActor
{
	GENERATED_BODY()
	
public:	

	AEnemyBlockingActor();

	// box for overlapping
	UPROPERTY(EditAnywhere)
	TObjectPtr<UBoxComponent> OverlapBox;

protected:

	virtual void BeginPlay() override;

public:	

	FVector GetBounds();

};
