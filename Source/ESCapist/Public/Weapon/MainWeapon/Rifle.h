// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Weapon/MainWeapon.h"
#include "Rifle.generated.h"

class AWeaponComponent;

UCLASS()
class ESCAPIST_API ARifle : public AMainWeapon
{
	GENERATED_BODY()
	
public:
	ARifle();


	virtual void PrimaryAttack() override;
	virtual void Optional() override;


	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "WeaponComponent")
	AWeaponComponent* ActorButt;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "WeaponComponent")
	TSubclassOf<AWeaponComponent> RefButt;
};
