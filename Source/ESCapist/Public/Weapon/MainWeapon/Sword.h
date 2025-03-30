// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Weapon/BaseWeapon.h"
#include "Sword.generated.h"

/**
 * 
 */
UCLASS()
class ESCAPIST_API ASword : public ABaseWeapon
{
	GENERATED_BODY()

	ASword();

	virtual void PrimaryAttack() override;
	virtual void Optional() override;
	
};
