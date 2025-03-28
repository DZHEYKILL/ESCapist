// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon/MainWeapon/Rifle.h"
#include "Weapon/WeaponComponent/WeaponComponent.h"

ARifle::ARifle()
{
}

void ARifle::PrimaryAttack()
{
	UE_LOG(LogTemp, Warning, TEXT("RIFLE"));
}

void ARifle::Optional()
{
}
