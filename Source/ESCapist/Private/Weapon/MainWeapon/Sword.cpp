// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon/MainWeapon/Sword.h"

ASword::ASword() 
{

	WeaponName = "Sword";
	WeaponType = EWeaponType::Melee;
	WeaponSlot = EWeaponSlot::Main;

	Components.Add("Handle", NULL);
	Components.Add("Parry", NULL);

}
void ASword::PrimaryAttack()
{
	UE_LOG(LogTemp, Warning, TEXT("Primary() called in Sword %s"), *GetName());
}

void ASword::Optional()
{
	UE_LOG(LogTemp, Warning, TEXT("Optional() called in Sword %s"), *GetName());





}


