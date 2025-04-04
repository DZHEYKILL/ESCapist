// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Character/Interactable.h" 
#include "ESCapistChar.generated.h"

class USpringArmComponent;
class UCameraComponent;
class ABaseWeapon;

UCLASS()
class ESCAPIST_API AESCapistChar : public ACharacter, public IInteractable
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AESCapistChar();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	USpringArmComponent* SpringArm;
	UPROPERTY(EditDefaultsOnly , BlueprintReadWrite)
	UCameraComponent* Camera;
	UCharacterMovementComponent* CharacterMovement;
	
	float DeltaTimeVar;
	
	//Movement
	UPROPERTY(EditDefaultsOnly)
	float WalkSpeed;
	UPROPERTY(EditDefaultsOnly)
	float SprintSpeed;
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly)
	bool bisSprint;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	bool bIsJump;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	bool bIsInAir;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	bool bIsCanBackFlip;

	void MoveForward(float AxisValue);
	void MoveRight(float AxisValue);

	void LookUp(float AxisValue);
	void Turn(float AxisValue);

	void JumpStart();
	void JumpStop();

	void SprintStart();
	void SprintStop();

	void Interact();
	
	//WallRunning
	UFUNCTION(BlueprintCallable)
	bool WallRunningSystem(int32 TraceDrct, int32 LaunchDrct, float RightLeftVelocity, float LaunchVelocity);
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	bool bisLeftWall;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	bool bisRightWall;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	bool bisWallRunning;


	//Weapon
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Weapon")
	ABaseWeapon* ActorMainWeapon;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Weapon")
	TSubclassOf<ABaseWeapon> RefMainWeapon;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Weapon")
	bool bisMainWeaponChoose;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	bool bisPrimaryAttack;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	bool bisOptionalAttack;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	bool bCanOptionalRifle;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	float DeltaRot;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	bool bAimRotateLeft;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	bool bAimRotateRight;

	void StartMainWeaponChoose();
	void StopMainWeaponChoose();

	void StartPrimaryAttackWeapon();
	void StopPrimaryAttackWeapon();

	UFUNCTION(BlueprintCallable)
	void StartOptionalWeapon();
	UFUNCTION(BlueprintCallable)
	void StopOptionalWeapon();
};
