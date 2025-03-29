// Fill out your copyright notice in the Description page of Project Settings.

#include "Weapon/BaseWeapon.h"
#include "Weapon/WeaponComponent/WeaponComponent.h"

// Sets default values
ABaseWeapon::ABaseWeapon()
{
	
    WeaponMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WeaponMesh"));
    RootComponent = WeaponMesh;

    WeaponName = "DefaultWeapon"; 
    WeaponType = EWeaponType::Gun;
    WeaponSlot = EWeaponSlot::Main;
}

