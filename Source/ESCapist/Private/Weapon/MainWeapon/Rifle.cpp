// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon/MainWeapon/Rifle.h"
#include "Weapon/WeaponComponent/WeaponComponent.h"

ARifle::ARifle()
{
	WeaponName = "M4";
	WeaponType = EWeaponType::Gun;
	WeaponSlot = EWeaponSlot::Main;


	Components.Add("Butt", NULL);
	Components.Add("Barrel", NULL);
	Components.Add("Clip", NULL);
	Components.Add("Grip", NULL);
	

}
void ARifle::BeginPlay()
{
	Super::BeginPlay();


}
void ARifle::PrimaryAttack()
{
	
	UE_LOG(LogTemp, Warning, TEXT("Primary() called in Rifle %s"), *GetName());
		
}

void ARifle::Optional()
{
	UE_LOG(LogTemp, Warning, TEXT("Optional() called in Rifle %s"), *GetName());


}
