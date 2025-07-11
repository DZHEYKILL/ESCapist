// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BaseWeapon.generated.h"

class AWeaponComponent;

UENUM(BlueprintType)
enum class EWeaponType : uint8
{
	Gun UMETA(DisplayName = "Gun"),
	Melee UMETA(DisplayName = "Melee")
};

UENUM(BlueprintType)
enum class EWeaponSlot : uint8
{
	Main UMETA(DisplayName = "Main"),
	Additional UMETA(DisplayName = "Additional")
};



UENUM(BlueprintType)
enum class EWeaponComponentType : uint8
{
	Butt UMETA(DisplayName = "Butt"),
	Barrel UMETA(DisplayName = "Barrel"),
	Clip UMETA(DisplayName = "Clip"),
	Grip UMETA(DisplayName = "Grip"),
};


UCLASS(Abstract)
class ESCAPIST_API ABaseWeapon : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABaseWeapon();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon")
	FString WeaponName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon")
	EWeaponType WeaponType;

	UPROPERTY(EditAnywhere, BlueprintReadOnly , Category = "Weapon")
	EWeaponSlot WeaponSlot;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	UStaticMeshComponent* WeaponMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	TMap<FString, AWeaponComponent*> Components;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	TArray<TSubclassOf<AWeaponComponent>> ComponentsRefArray;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	bool bReload;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	int32 ClipInt;

	//Attributes Rifle
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Attributes")
	float Damage;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Attributes")
	float FireRate;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Attributes")
	float Ammo;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Attributes")
	float Recoil;

	//Attributes Sword
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Attributes")
	float SpintBuff;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Attributes")
	float JumpBuff;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Attributes")
	int64 ParryMax = 5;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Attributes")
	int64 ParryCurrent = 5;

	virtual void PrimaryAttack() PURE_VIRTUAL(ABaseWeapon::PrimaryAttack, );

	virtual void Optional() PURE_VIRTUAL(ABaseWeapon::Optional, );

	UFUNCTION(BlueprintCallable)
	virtual void UpdateAttributes() PURE_VIRTUAL(ABaseWeapon::UpdateAttributes, );

	virtual void Reload() PURE_VIRTUAL(ABaseWeapon::UpdateAttributes, );
};
