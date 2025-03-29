// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Character/Interactable.h" 
#include "Weapon/BaseWeapon.h"
#include "WorkBench.generated.h"

class AWeaponComponent;

UCLASS()
class ESCAPIST_API AWorkBench : public AActor , public IInteractable
{

	GENERATED_BODY()
	
public:	

	AWorkBench();


	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapons")
	TSubclassOf<ABaseWeapon> MainWeaponToSet;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapons")
	TSubclassOf<ABaseWeapon> AdditionalWeaponToSet;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WeaponComponents")
	TSubclassOf<AWeaponComponent> ComponentToSet;


	virtual void Interact_Implementation(APawn* InstigatorPawn) override;

	

};
