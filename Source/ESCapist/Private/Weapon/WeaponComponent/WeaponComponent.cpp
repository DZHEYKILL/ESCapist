// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon/WeaponComponent/WeaponComponent.h"

// Sets default values
AWeaponComponent::AWeaponComponent()
{

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("DefaultScene"));
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMesh->SetupAttachment(RootComponent);
}



