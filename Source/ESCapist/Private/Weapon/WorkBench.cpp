// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon/WorkBench.h"

// Sets default values
AWorkBench::AWorkBench()
{


}

void AWorkBench::Interact_Implementation(APawn* InstigatorPawn)
{
	if (InstigatorPawn)
	{
		UE_LOG(LogTemp, Warning, TEXT("Work Bench SU4KA! %s"), *InstigatorPawn->GetName());
		return;
	}
}
/*

void AWorkBench::AddWeaponComponent(TMap<EWeaponComponentType, AWeaponComponent*> Type, TSubclassOf<AWeaponComponent> WeaponClass)
{
    if (!HasAuthority() || !WeaponClass) return;

    FVector SpawnLocation = GetActorLocation();
    FRotator SpawnRotation = FRotator::ZeroRotator;

    AWeaponComponent* NewWeapon = GetWorld()->SpawnActor<AWeaponComponent>(WeaponClass, SpawnLocation, SpawnRotation);
    if (!NewWeapon) return;

    Type.Add(Type, NewWeapon);
}
*/