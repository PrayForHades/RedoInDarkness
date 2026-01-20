#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "BaseEnemyCharacter.generated.h"

UCLASS()
class REDOINDARKNESS_API ABaseEnemyCharacter : public APawn
{
	GENERATED_BODY()

public:

	//==============================================================
	// PROPERTIES & VARIABLES
	//==============================================================

	friend class AEnemyBlockingActor;

	//==============================================================
	// FUNCTIONS
	//==============================================================

	ABaseEnemyCharacter();

protected:

	//==============================================================
	// PROPERTIES & VARIABLES
	//==============================================================

	//==============================================================
	// FUNCTIONS
	//==============================================================

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

public:	

};
