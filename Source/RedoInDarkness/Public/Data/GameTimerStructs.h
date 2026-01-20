#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"

#include "GameTimerStructs.generated.h"

UENUM()
enum class EGameTimerState : uint8
{
	EGTS_None UMETA(DisplayName = "Timer Did Not Start Yet"),
	EGTS_Ongoing UMETA(DisplayName = "Timer Ongoing"),
	EGTS_Pause UMETA(DisplayName = "Timer Paused"),
	EGTS_Finish UMETA(DisplayName = "Timer Finished")
};

USTRUCT()
struct FGameTimerData : public FTableRowBase
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere)
	EGameTimerState GameTimerState;

	UPROPERTY(VisibleAnywhere)
	float Time;
};