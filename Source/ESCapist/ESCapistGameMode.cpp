// Copyright Epic Games, Inc. All Rights Reserved.

#include "ESCapistGameMode.h"
#include "ESCapistCharacter.h"
#include "UObject/ConstructorHelpers.h"

AESCapistGameMode::AESCapistGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}
