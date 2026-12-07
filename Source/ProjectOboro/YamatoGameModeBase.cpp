#include "YamatoGameModeBase.h"

#include "YamatoCharacter.h"
#include "YamatoPlayerController.h"

AYamatoGameModeBase::AYamatoGameModeBase()
{
	DefaultPawnClass = AYamatoCharacter::StaticClass();

	PlayerControllerClass = AYamatoPlayerController::StaticClass();
}