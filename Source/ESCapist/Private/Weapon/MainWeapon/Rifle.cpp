// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon/MainWeapon/Rifle.h"
#include "Weapon/WeaponComponent/WeaponComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Weapon/Bullet.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"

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
	
	if (MuzzleFlashSystem)
	{
		

		FVector MuzzleLocation = WeaponMesh->GetSocketLocation("Muzzle_Socket");
		FRotator MuzzleRotation = WeaponMesh->GetSocketRotation("Muzzle_Socket");

		
		
		UNiagaraFunctionLibrary::SpawnSystemAttached(
			MuzzleFlashSystem,                       
			WeaponMesh,                               
			"Muzzle_Socket",                      
			FVector::ZeroVector,                     
			FRotator::ZeroRotator,                   
			EAttachLocation::SnapToTargetIncludingScale, 
			true
		);
		

	}

	FVector Start = CameraManager->GetCameraLocation();
	FVector End =  CameraManager->GetActorForwardVector() * 20'000.0f + Start ;
	FHitResult HitResult;

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);


	bool bHit = GetWorld()->LineTraceSingleByChannel(
		HitResult,
		Start,
		End,
		ECC_Visibility,
		QueryParams);

	DrawDebugSphere(GetWorld(), HitResult.ImpactPoint, 2.0f, 1, FColor::Red, false, 1.0f);

	if (bHit)
	{
		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
		SpawnParams.Owner = this;

		FVector BulletLocation = WeaponMesh->GetSocketLocation("Bullet_Socket");
		//FRotator  BulletRotation = UKismetMathLibrary::FindLookAtRotation(Start, HitResult.ImpactPoint);

		FVector CorrectedDirection = (HitResult.ImpactPoint - BulletLocation).GetSafeNormal();
		FRotator BulletRotation = CorrectedDirection.Rotation();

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


