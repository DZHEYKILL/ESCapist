// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon/MainWeapon/Rifle.h"
#include "Weapon/WeaponComponent/WeaponComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Weapon/Bullet.h"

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
	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (PC)
	{
		CameraManager = PC->PlayerCameraManager;
	}


}
void ARifle::PrimaryAttack()
{
	
	UE_LOG(LogTemp, Warning, TEXT("Primary() called in Rifle %s"), *GetName());
		

	FVector Start = WeaponMesh->GetSocketLocation("Bullet_Socket");
	FVector End =  CameraManager->GetActorForwardVector() * 20'000.0f + Start ;
	FHitResult HitResult;

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);

	DrawDebugLine(GetWorld(), Start, End, FColor::Green, false, 2.0f, 0, 2.0f);

	bool bHit = GetWorld()->LineTraceSingleByChannel(
		HitResult,
		Start,
		End,
		ECC_Visibility,
		QueryParams);

	if (bHit)
	{
		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
		SpawnParams.Owner = this;

		FVector BulletLocation = WeaponMesh->GetSocketLocation("Bullet_Socket");
		FRotator  BulletRotation = UKismetMathLibrary::FindLookAtRotation(Start, HitResult.ImpactPoint);

		GetWorld()->SpawnActor<ABullet>(
			Bullet,
			BulletLocation,
			BulletRotation,
			SpawnParams);
	}
}

void ARifle::Optional()
{
	UE_LOG(LogTemp, Warning, TEXT("Optional() called in Rifle %s"), *GetName());


}


