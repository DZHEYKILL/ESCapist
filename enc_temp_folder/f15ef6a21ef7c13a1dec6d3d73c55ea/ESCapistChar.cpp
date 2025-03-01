// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/ESCapistChar.h"

// Sets default values
AESCapistChar::AESCapistChar()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AESCapistChar::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AESCapistChar::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AESCapistChar::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

