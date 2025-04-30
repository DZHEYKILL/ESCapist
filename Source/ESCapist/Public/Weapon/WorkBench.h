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



};
