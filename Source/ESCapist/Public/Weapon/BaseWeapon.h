// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BaseWeapon.generated.h"

UENUM(BlueprintType)
enum class EWeaponType : uint8
{
	Gun UMETA(DisplayName = "Gun"),
	Melee UMETA(DisplayName = "Melee")
};
UCLASS(Abstract)
class ESCAPIST_API ABaseWeapon : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABaseWeapon();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	FString WeaponName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	EWeaponType WeaponType;


	virtual void PrimaryAttack() PURE_VIRTUAL(ABaseWeapon::PrimaryAttack, );

	virtual void Optional() PURE_VIRTUAL(ABaseWeapon::Optional, );

};
