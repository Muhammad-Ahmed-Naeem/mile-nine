// Copyright Epic Games, Inc. All Rights Reserved.

#include "MileNineGameMode.h"
#include "MileNineCharacter.h"
#include "UObject/ConstructorHelpers.h"

AMileNineGameMode::AMileNineGameMode()
	: Super()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnClassFinder(TEXT("/Game/FirstPerson/Blueprints/BP_FirstPersonCharacter"));
	DefaultPawnClass = PlayerPawnClassFinder.Class;

}
