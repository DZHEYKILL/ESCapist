// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon/WeaponComponent/WeaponComponent.h"

// Sets default values
AWeaponComponent::AWeaponComponent()
{
	RootScene = CreateDefaultSubobject<USceneComponent>(TEXT("RootScene"));
	RootComponent = RootScene;

	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMesh->SetupAttachment(RootScene);
}


