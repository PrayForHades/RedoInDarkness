#include "Player/RedoInDarknessPlayerController.h"
#include "Player/RedoInDarknessCharacter.h"
#include "UserInterfaces/RedoInDarknessHUD.h"
#include "UserInterfaces/CharacterOverlay.h"

#include "Components/TextBlock.h"
#include "Kismet/KismetTextLibrary.h"
#include "Framework/Application/SlateApplication.h"

void ARedoInDarknessPlayerController::BeginPlay()
{
	Super::BeginPlay();

	// gets hud
	DarknessHUD = Cast<ARedoInDarknessHUD>(GetHUD());
	// checks if hud is available
	if (DarknessHUD)
	{
		// adds overlay
		DarknessHUD->AddCharacterOverlay();
		HideCharacterOverlay();
	}

	FSlateApplication::Get().OnApplicationActivationStateChanged()
		.AddUObject(this, &ARedoInDarknessPlayerController::OnWindowFocusChanged);
}

void ARedoInDarknessPlayerController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// checks if overlay and stats are updated
	PollInit();
}

void ARedoInDarknessPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	// gets DarknessCharacter
	DarknessCharacter = Cast<ARedoInDarknessCharacter>(InPawn);
	if (DarknessCharacter)
	{
		// sets players health on HUD
		SetHUDHealth(DarknessCharacter->GetHealth(), DarknessCharacter->GetMaxHealth());
	}
}

void ARedoInDarknessPlayerController::PollInit()
{
	if (CharacterOverlay == nullptr)
	{
		if (DarknessHUD && DarknessHUD->CharacterOverlay)
		{
			// sets character overlay from DarknessHUD
			CharacterOverlay = DarknessHUD->CharacterOverlay;
			if (CharacterOverlay)
			{
				// initializes stats on screen
				if (bInitializeHealth) SetHUDHealth(HUDHealth, HUDMaxHealth);
				if (bInitializeSpeed) SetHUDSpeed(HUDSpeed);
				if (bInitializeTime) SetHUDTime(HUDTime);
			}
		}
	}
}

void ARedoInDarknessPlayerController::OnWindowFocusChanged(bool bIsFocused)
{
	if (!bIsFocused)
	{
		IsFocusLost.Broadcast(true);
	}
	else
	{
		IsFocusLost.Broadcast(false);
	}
}

void ARedoInDarknessPlayerController::SetHUDSpeed(float Speed)
{
	// checks if DarknessHUD is nullptr, if it is, casts to it, if not, set to itself
	DarknessHUD = DarknessHUD == nullptr ? Cast<ARedoInDarknessHUD>(GetHUD()) : DarknessHUD;
	// safe bool to check if SpeedText is valid
	bool bHUDValid = DarknessHUD &&
		DarknessHUD->CharacterOverlay &&
		DarknessHUD->CharacterOverlay->SpeedText;

	if (bHUDValid)
	{
		// gets a string from a ceiled speed
		FText TempSpeedText = FText::FromString(FString::Printf(TEXT("%i"), FMath::CeilToInt(Speed / 8)));
		FText AppendedSpeedText = FText::Format(FText::FromString("Speed - {TempSpeedText}"), TempSpeedText);
		// sets the SpeedText as TempSpeedText
		DarknessHUD->CharacterOverlay->SpeedText->SetText((AppendedSpeedText));
	}

	// if bHUDValid is not valid
	else
	{
		// allows PollInit to set speed on HUD
		bInitializeSpeed = true;
		HUDSpeed = Speed / 8;
	}
}

void ARedoInDarknessPlayerController::SetHUDHealth(float Health, float MaxHealth)
{
	// checks if DarknessHUD is nullptr, if it is, casts to it, if not, set to itself
	DarknessHUD = DarknessHUD == nullptr ? Cast<ARedoInDarknessHUD>(GetHUD()) : DarknessHUD;
	// safe bool to check if HealthText is valid
	bool bHUDValid = DarknessHUD &&
		DarknessHUD->CharacterOverlay &&
		DarknessHUD->CharacterOverlay->HealthText;

	if (bHUDValid)
	{
		// gets a string from a ceiled health
		FString TempHealthText = FString::Printf(TEXT("%d/%d"), FMath::CeilToInt(Health), FMath::CeilToInt(MaxHealth));
		// sets the HealthText as TempHealthText
		DarknessHUD->CharacterOverlay->HealthText->SetText(FText::FromString(TempHealthText));
	}

	// if bHUDValid is not valid
	else
	{
		// allows PollInit to set Health on HUD
		bInitializeHealth = true;
		HUDHealth = Health;
		HUDMaxHealth = MaxHealth;
	}
}

void ARedoInDarknessPlayerController::SetHUDTime(float Time)
{
	// checks if DarknessHUD is nullptr, if it is, casts to it, if not, set to itself
	DarknessHUD = DarknessHUD == nullptr ? Cast<ARedoInDarknessHUD>(GetHUD()) : DarknessHUD;
	// safe bool to check if TimeText is valid
	bool bHUDValid = DarknessHUD &&
		DarknessHUD->CharacterOverlay &&
		DarknessHUD->CharacterOverlay->TimeText;

	if (bHUDValid)
	{
		// gets a FText from a rounded time
		FText TempTimeText = UKismetTextLibrary::Conv_FloatToText(Time, ERoundingMode::HalfToEven, false, true, 1, 3, 1, 1);
		FText AppendedTimeText = FText::Format(FText::FromString("Time - {TempTimeText}"), TempTimeText);
		// sets the TimeText as TempTimeText
		DarknessHUD->CharacterOverlay->TimeText->SetText(AppendedTimeText);

		// if time is 0, make the text invisible
		if (Time == 0.f) DarknessHUD->CharacterOverlay->TimeText->SetVisibility(ESlateVisibility::Collapsed);
		// else turn the visibility on
		else DarknessHUD->CharacterOverlay->TimeText->SetVisibility(ESlateVisibility::Visible);
	}

	// if bHUDValid is not valid
	else
	{
		// allows PollInit to set Time on HUD
		bInitializeTime = true;
		HUDTime = Time;
	}
}

void ARedoInDarknessPlayerController::HideCharacterOverlay()
{
	DarknessHUD->CharacterOverlay->SetVisibility(ESlateVisibility::Collapsed);
}

void ARedoInDarknessPlayerController::ShowCharacterOverlay()
{
	DarknessHUD->CharacterOverlay->SetVisibility(ESlateVisibility::Visible);
}
