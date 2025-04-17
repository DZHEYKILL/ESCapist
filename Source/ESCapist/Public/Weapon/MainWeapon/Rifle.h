// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Weapon/BaseWeapon.h"
#include "Rifle.generated.h"



UCLASS()
class ESCAPIST_API ARifle : public ABaseWeapon
{
	GENERATED_BODY()

	ARifle();

	virtual void BeginPlay() override;


	virtual void PrimaryAttack() override;
	void RepeatPrimaryAttack();

	virtual void Optional() override;
};
