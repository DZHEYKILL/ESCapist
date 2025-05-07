// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PhysicsEngine/PhysicalAnimationComponent.h"
#include "BaseEnemy.generated.h"



UCLASS()
class ESCAPIST_API ABaseEnemy : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ABaseEnemy();


	virtual void BeginPlay() override;

	virtual void Tick(float DeltaTime) override;

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	//Components
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Physics")
	UPhysicalAnimationComponent* PhysicalAnimation;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Physics")
	FPhysicalAnimationData PhysAnimSettings;
	//Basics
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Stats")
	float HitPoints;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Stats")
	float EnemyDamage;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Stats")
	FString EnemyName;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Stats")
	bool bIsAlive;

	void Attack();

	void DealDamage();

	UFUNCTION()
	void OnMyPointDamage(
		AActor* DamagedActor,
		float Damage,
		AController* InstigatedBy,
		FVector HitLocation,
		UPrimitiveComponent* FHitComponent,
		FName BoneName,
		FVector ShotFromDirection,
		const UDamageType* DamageType,
		AActor* DamageCauser);

};
