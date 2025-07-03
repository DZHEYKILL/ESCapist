// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Character/Interactable.h" 
#include "Weapon/BaseWeapon.h"
#include "WorkBench.generated.h"

class AESCapistChar;
class ABaseWeapon;
class AWeaponComponent;
class UCameraComponent;

UCLASS()
class ESCAPIST_API AWorkBench : public AActor , public IInteractable
{

	GENERATED_BODY()
	
public:	

	AWorkBench();

	virtual void BeginPlay() override;

	virtual void Interact_Implementation(APawn* InstigatorPawn) override;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapons")
	AESCapistChar* ESCapistChar;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapons")
	TSubclassOf<AESCapistChar>ESCapistCharRef;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Component")
	USceneComponent* Scene;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapons")
	ABaseWeapon* ActorMainWeapon;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapons")
	TSubclassOf<ABaseWeapon> MainWeaponToSet;
	UFUNCTION(BlueprintCallable)
	void SetWeapon(TSubclassOf<ABaseWeapon> WeaponToSet);

	//UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WeaponComponents")
	//TSubclassOf<AWeaponComponent> ComponentToSet;
	//UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WeaponComponents")
	//FString ComponentNameToSet;
	UFUNCTION(BlueprintCallable)
	void SetComponent(FString ComponentNameToSet,TSubclassOf<AWeaponComponent> ComponentToSet);
	UFUNCTION(BlueprintCallable)
	AWeaponComponent* GetComponent(FString ComponentNameToSet);

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Weapons")
	bool bM4A4;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Weapon Components")
	bool bSword_lvl1;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Weapon Components")
	bool bSword_lvl2;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Weapon Components")
	bool bSword_lvl3;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Weapon Components")
	bool bBarrel_lvl1;
	UPROPERTY(EditDefaultsOnly ,BlueprintReadWrite, Category = "Weapon Components")
	bool bBarrel_lvl2;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Weapon Components")
	bool bBarrel_lvl3;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Weapon Components")
	bool bBarrel_lvl4;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Weapon Components")
	bool bButt_lvl1;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Weapon Components")
	bool bButt_lvl2;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Weapon Components")
	bool bButt_lvl3;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Weapon Components")
	bool bClip_lvl1;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Weapon Components")
	bool bClip_lvl2;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Weapon Components")
	bool bClip_lvl3;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Weapon Components")
	bool bGrip_lvl1;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Weapon Components")
	bool bGrip_lvl2;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Weapon Components")
	bool bGrip_lvl3;

};
