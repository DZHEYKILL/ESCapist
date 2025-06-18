// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Weapon/BaseWeapon.h"
#include "Rifle.generated.h"

class ABullet;
class UNiagaraSystem;


UCLASS()
class ESCAPIST_API ARifle : public ABaseWeapon
{
	GENERATED_BODY()

	ARifle();

	virtual void BeginPlay() override;

public:

	//Rifle Attributes
	

	UPROPERTY()
	APlayerCameraManager* CameraManager;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	TSubclassOf<ABullet> Bullet;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<AActor> BullerFired;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects")
	UNiagaraSystem* MuzzleFlashSystem;
	UPROPERTY(EditDefaultsOnly, Category = "Weapon|FX")
	USoundBase* FireSound;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	FTimerHandle ReloadTimer;
	

	virtual void PrimaryAttack() override;
	virtual void Optional() override;

	
	virtual void UpdateAttributes() override;

	virtual void Reload() override;

	float GetComponentValue(const FString& Name);

};
