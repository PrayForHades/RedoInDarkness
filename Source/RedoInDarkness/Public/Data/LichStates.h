#pragma once

#include "CoreMinimal.h"

UENUM(BlueprintType)
enum class ELichStates : uint8
{
	ELS_Spawning UMETA(DisplayName = "Spawning"),
	ELS_CalculatingLocation UMETA(DisplayName = "CalculatingLocation"),
	ELS_Moving UMETA(DisplayName = "Moving"),
	ELS_PreparingToAttack UMETA(DisplayName = "PreparingToAttack"),
	ELS_Attacking UMETA(DisplayName = "Attacking"),
	ELS_None UMETA(DisplayName = "None")
};