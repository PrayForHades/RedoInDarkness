// Fill out your copyright notice in the Description page of Project Settings.


#include "Interactables/Sun.h"
#include "GameModes/RedoInDarknessGameMode.h"

#include "Components/DirectionalLightComponent.h"
#include "Components/SkyLightComponent.h"
#include "Engine/DirectionalLight.h"
#include "Kismet/GameplayStatics.h"


// Sets default values
ASun::ASun()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	DirectionalLight = CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("DirectionalLight"));
	DirectionalLight->Intensity = 1.f;
	DirectionalLight->bUseTemperature = true;
	DirectionalLight->bEnableLightShaftOcclusion = true;
	DirectionalLight->DynamicShadowDistanceMovableLight = 20000.f;
	DirectionalLight->bUseRayTracedDistanceFieldShadows = false;
	DirectionalLight->bCastShadowsOnClouds = true;
	DirectionalLight->bCastShadowsOnAtmosphere = true;
	DirectionalLight->LightSourceAngle = 2;
	DirectionalLight->Mobility = EComponentMobility::Movable;

	SkyLight = CreateDefaultSubobject<USkyLightComponent>(TEXT("SkyLight"));
	SkyLight->bRealTimeCapture = true;
}

// Called when the game starts or when spawned
void ASun::BeginPlay()
{
	Super::BeginPlay();

	DaylightSunRotation = GetActorRotation();
	DesiredSunRotation = GetActorRotation();

	DarknessGameMode = Cast<ARedoInDarknessGameMode>(UGameplayStatics::GetGameMode(this));
	if (DarknessGameMode)
	{
		DarknessGameMode->SetSun(this);
	}
}

// Called every frame
void ASun::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bNeedsLightingAdjustment)
	{
		ChangeLighting(DeltaTime);
	}
}

void ASun::ChangeLighting(float DeltaTime)
{
	DirectionalLight->SetWorldRotation(FMath::RInterpTo(DirectionalLight->GetRelativeRotation(), DesiredSunRotation, DeltaTime, SunPositionInterpSpeed));
	SkyLight->SetLightColor(FMath::CInterpTo(SkyLight->LightColor, { 0.f, 0.f, 0.f }, DeltaTime, SunPositionInterpSpeed));

	if (DirectionalLight->GetRelativeRotation().Equals(DesiredSunRotation, 1.f))
	{
		bNeedsLightingAdjustment = false;
	}
}