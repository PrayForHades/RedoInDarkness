#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Sun.generated.h"

class UDirectionalLightComponent;
class ADirectionalLight;
class ARedoInDarknessGameMode;
class USkyLightComponent;

UCLASS()
class REDOINDARKNESS_API ASun : public AActor
{
	GENERATED_BODY()
	
public:	

	ASun();

	// reference to darkness game mode
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<ARedoInDarknessGameMode> DarknessGameMode;
	
	/* components */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sky")
	TObjectPtr<UDirectionalLightComponent> DirectionalLight;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sky")
	TObjectPtr<USkyLightComponent> SkyLight;

	/*
		variables for changing suns position
	*/
	UPROPERTY(EditAnywhere)
	float SunPositionInterpSpeed = 0.5f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRotator DaylightSunRotation;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRotator NightlightSunRotation{ 20.f, 0.f, 0.f };
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRotator DesiredSunRotation;

	// is checked to see if sun needs to be adjusted
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bNeedsLightingAdjustment = false;

protected:

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	// adjusts sun
	void ChangeLighting(float DeltaTime);


public:	

};
