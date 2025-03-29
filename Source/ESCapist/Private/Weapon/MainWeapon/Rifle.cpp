// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon/MainWeapon/Rifle.h"
#include "Weapon/WeaponComponent/WeaponComponent.h"

ARifle::ARifle()
{
	WeaponName = "M4";
	WeaponType = EWeaponType::Gun;
	WeaponSlot = EWeaponSlot::Main;
	//WeaponMesh = Body


	//Components.Add(EWeaponComponentType::Butt, NewObject<AWeaponComponent>(this, AWeaponComponent::StaticClass()));

}
void ARifle::PrimaryAttack()
{
	UE_LOG(LogTemp, Warning, TEXT("Primary() вызван в %s"), *GetName());
}

void ARifle::Optional()
{
	UE_LOG(LogTemp, Warning, TEXT("Optional() вызван в %s"), *GetName());
}
