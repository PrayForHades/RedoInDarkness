#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"

#include "PortalDataStructs.generated.h"

class UNiagaraSystem;
class USoundBase;

UENUM()
enum class EPortalState : uint8
{
	EPS_Start UMETA(DisplayName = "Start"),
	EPS_Checkpoint UMETA(DisplayName = "Checkpoint"),
	EPS_Finish UMETA(DisplayName = "Finish"),
	EPS_None UMETA(DisplayName = "None")
};

USTRUCT()
struct FPortalAssetData
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere)
	UNiagaraSystem* PortalMesh;

	UPROPERTY(EditAnywhere)
	UParticleSystem* PortalInteractionEffect;

	UPROPERTY(EditAnywhere)
	USoundBase* PortalSound;

	UPROPERTY(EditAnywhere)
	USoundBase* PortalInteractionSound;
};

USTRUCT()
struct FPortalData : public FTableRowBase
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere, Category = "Portal Data")
	FName ID;

	UPROPERTY(EditAnywhere, Category = "Portal Data")
	EPortalState PortalState;

	UPROPERTY(EditAnywhere, Category = "Portal Data")
	FPortalAssetData PortalAssetData;
};