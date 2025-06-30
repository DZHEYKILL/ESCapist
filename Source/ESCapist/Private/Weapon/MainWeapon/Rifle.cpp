// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon/MainWeapon/Rifle.h"
#include "Weapon/WeaponComponent/WeaponComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Weapon/Bullet.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"
#include "Kismet/GameplayStatics.h" 

ARifle::ARifle()
{
	WeaponName = "Rifle";
	WeaponType = EWeaponType::Gun;
	WeaponSlot = EWeaponSlot::Main;


	Components.Add("Butt", NULL);
	Components.Add("Barrel", NULL);
	Components.Add("Clip", NULL);
	Components.Add("Grip", NULL);

	bReload = false;
	
}
void ARifle::BeginPlay()
{
	Super::BeginPlay();

	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (PC)
	{
		CameraManager = PC->PlayerCameraManager;
	}



	UpdateAttributes();

}

float ARifle::GetComponentValue(const FString& Name)
	{

		AWeaponComponent** Component = Components.Find(Name);
		if (Component)
		{
			return (*Component)->Value ;
		}
		else
		{
			return 0.0f;
		}
	}

void ARifle::PrimaryAttack()
{
	
	//UE_LOG(LogTemp, Warning, TEXT("Primary() called in Rifle %s"), *GetName());


	if (Ammo != 0.0f && ClipInt != -1)
	{
		//bReload = false;
		Ammo--;
		
		if (MuzzleFlashSystem)
		{
			//Take Muzzle Socket from barrel comp;
			AWeaponComponent** Component = Components.Find("Barrel");

			if (Component)
			{
				FVector MuzzleLocation = (*Component)->StaticMesh->GetSocketLocation("Muzzle_Socket");
				FRotator MuzzleRotation = (*Component)->StaticMesh->GetSocketRotation("Muzzle_Socket");

				UNiagaraFunctionLibrary::SpawnSystemAttached(
					MuzzleFlashSystem,                       
					(*Component)->StaticMesh,
					"Muzzle_Socket",                      
					FVector::ZeroVector,                     
					FRotator::ZeroRotator,
					EAttachLocation::SnapToTargetIncludingScale, 
					true
				);
				

				if (FireSound)
				{
					UGameplayStatics::PlaySoundAtLocation(GetWorld(), FireSound, MuzzleLocation);
				}
			}
				
		

		}

		FVector Start = CameraManager->GetCameraLocation() + CameraManager->GetActorForwardVector() * 100.0f;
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
			FVector CorrectedDirection = (HitResult.ImpactPoint - BulletLocation).GetSafeNormal();
			FRotator BulletRotation = CorrectedDirection.Rotation();

			GetWorld()->SpawnActor<ABullet>(
				Bullet,
				BulletLocation,
				BulletRotation,
				SpawnParams);

			AActor* Shell = GetWorld()->SpawnActor<AActor>(
				BullerFired,
				BulletLocation,
				WeaponMesh->GetSocketRotation("Bullet_Socket"),
				SpawnParams);

			if (Shell)
			{
				

				UStaticMeshComponent* ShellMeshComponent = Shell->FindComponentByClass<UStaticMeshComponent>();

				if (ShellMeshComponent)
				{
					FVector ImpulseDrct = WeaponMesh->GetSocketRotation("Bullet_Socket").Quaternion().GetRightVector() * 150.0f;

					ShellMeshComponent->AddImpulse(ImpulseDrct, NAME_None, true);
				}

			}
		}

		

	}
	else
	{
		Reload();
	}
	
}

void ARifle::Optional()
{
	UE_LOG(LogTemp, Warning, TEXT("Optional() called in Rifle %s"), *GetName());


}

void ARifle::UpdateAttributes()
{
	Damage = GetComponentValue("Barrel");

	FireRate = GetComponentValue("Barrel");

	Ammo = GetComponentValue("Clip");

	Recoil = GetComponentValue("Butt") + GetComponentValue("Grip");
}

void ARifle::Reload()
{
	if (ClipInt != 0)
	{
		

		bReload = true;

		float ReloadTime;

		if (Ammo == 0.0f)
		{
			ReloadTime = 1.5f;
		}
		else
		{
			ReloadTime = 1.0f;
		}
		FTimerDelegate TimerDel;
		TimerDel.BindLambda([this]()
			{
				ClipInt--;
				Ammo = GetComponentValue("Clip");
				bReload = false;
			});

		GetWorld()->GetTimerManager().SetTimer(ReloadTimer, TimerDel, ReloadTime, false);
	}

	
}



