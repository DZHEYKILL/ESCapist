// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Weapon/BaseWeapon.h"
#include "MainWeapon.generated.h"



UCLASS()
class ESCAPIST_API AMainWeapon : public ABaseWeapon
{
	GENERATED_BODY()
	
public:
	AMainWeapon();

	UFUNCTION(BlueprintCallable)
	virtual void PrimaryAttack() override;
	virtual void Optional() override;


};
