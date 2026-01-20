#include "UserInterfaces/RedoInDarknessHUD.h"
#include "UserInterfaces/CharacterOverlay.h"

void ARedoInDarknessHUD::AddCharacterOverlay()
{
	// gets player controller
	APlayerController* PlayerController = GetOwningPlayerController();
	// checks if PlayerController and CharacterOverlayClass are not null
	if (PlayerController && CharacterOverlayClass)
	{
		// created overlay
		CharacterOverlay = CreateWidget<UCharacterOverlay>(PlayerController, CharacterOverlayClass);
		// adds it to viewport
		CharacterOverlay->AddToViewport();
	}
}
