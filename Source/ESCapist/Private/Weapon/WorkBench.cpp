// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon/WorkBench.h"
#include "Weapon/BaseWeapon.h"
#include "Weapon/MainWeapon.h"
#include "Weapon/MainWeapon/Rifle.h"
#include "Weapon/MainWeapon/Sword.h"

// Sets default values
AWorkBench::AWorkBench()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AWorkBench::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AWorkBench::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AWorkBench::Interact_Implementation(APawn* InstigatorPawn)
{
	if (!InstigatorPawn)
	{

		UE_LOG(LogTemp, Warning, TEXT("Work Bench SU4KA! %s"), *InstigatorPawn->GetName());

		return;
	}
}