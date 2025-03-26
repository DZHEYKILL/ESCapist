// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Weapon/MainWeapon.h"
#include "Sword.generated.h"

/**
 * 
 */
UCLASS()
class ESCAPIST_API ASword : public AMainWeapon
{
	GENERATED_BODY()
public:
	ASword();


	virtual void PrimaryAttack() override;
	virtual void Optional() override;
};
