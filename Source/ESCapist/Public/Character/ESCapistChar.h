// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Character/Interactable.h" 
#include "ESCapistChar.generated.h"

class USpringArmComponent;
class UCameraComponent;
class ABaseWeapon;
class ABaseEnemy;

UCLASS()
class ESCAPIST_API AESCapistChar : public ACharacter, public IInteractable
{
	GENERATED_BODY()

public:
	
	AESCapistChar();

protected:
	
	virtual void BeginPlay() override;

public:	

	virtual void Tick(float DeltaTime) override;
	
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	USpringArmComponent* SpringArm;
	UPROPERTY(EditDefaultsOnly , BlueprintReadWrite)
	UCameraComponent* Camera;
	UCharacterMovementComponent* CharacterMovement;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	bool bInSafeZone;

	float DeltaTimeVar;
	

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Stats")
	float HitPoints;

	//Camera
	UPROPERTY()
	APlayerCameraManager* CameraManager;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Camera")
	FVector DefaultSocketOffset = FVector(0.0f, 75.0f, 0.0f);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	FPostProcessSettings DefaultPostProcessSettings;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	FPostProcessSettings SlowMoPostProcessSettings;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	bool ZoomCamera;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	bool RightViewPoint;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	bool FovScale;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	float DefaultFov;

	//Movement
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement")
	float LookYaw;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement")
	float LookPitch;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement")
	float WalkSpeed;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement")
	float SprintSpeed;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement")
	bool bisSprint;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement")
	float JumpVelocity;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement")
	bool bIsCanMove;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement")
	bool bIsJump;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement")
	bool bIsInAir;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement")
	bool bIsCanBackFlip;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement")
	bool bRandomBool;

	//Movement
	void MoveForward(float AxisValue);
	void MoveRight(float AxisValue);

	void LookUp(float AxisValue);
	void Turn(float AxisValue);

	void JumpStart();
	void JumpStop();

	void SprintStart();
	void SprintStop();

	void Interact();
	
	void AimAssist();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AimAssist")
	bool bAimAssist;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AimAssist")
	float AimAssistStrength;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "AimAssist")
	TSubclassOf<ABaseEnemy> EnemyClassRef;

	//WallRunning
	UFUNCTION(BlueprintCallable)
	bool WallRunningSystem(float TraceDrct, float LaunchDrct, float RightLeftVelocity, float LaunchVelocity);
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	bool bisLeftWall;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	bool bisRightWall;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	bool bCanWallRun;

	//Covering
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Covering")
	bool bCanCover;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Covering")
	bool bIsCovering;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Covering")
	bool bCanPickRightWall;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Covering")
	bool bCanPickLeftWall;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Covering")
	FVector CenterCoverWallTraceStart;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Covering")
	FVector RightCoverWallPick;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Covering")
	FVector LeftCoverWallPick;

	UFUNCTION(BlueprintCallable)
	FVector RoundVector(FVector VectorToRound, int NumberOfRound);
	UFUNCTION(BlueprintCallable)
	void Cover(float Alpha);
	UFUNCTION(BlueprintCallable)
	void CoveringSystem();
	UFUNCTION(BlueprintCallable)
	FVector CoveringWallForPick(float Position);
	

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	bool bAimRotateLeft;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	bool bAimRotateRight;

	//Abilities
	UFUNCTION(BlueprintCallable)
	void SlowMotion(float Alpha);
	UPROPERTY(EditDefaultsOnly,BlueprintReadWrite, Category = "Ability")
	float SlowMotionDuration;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Ability")
	float SlowMotionCoolDownf;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Ability")
	bool bHaveSlowMotion;

	UFUNCTION(BlueprintCallable)
	void Blink(float Alpha);
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Ability")
	float BlinkDuration;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Ability")
	float BlinkCoolDown;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Ability")
	bool bHaveBlink;

	//Thanatioum
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	int32 Thanatium;

	//WorkBench
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "WorkBench")
	bool bisWorkOnBench;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "WorkBench")
	bool bPutWeaponOnTable;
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

	//Sword
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	float AttackRange;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Parry")
	AActor* ParryBoxActor;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Parry")
	TSubclassOf<AActor> ParryBoxRef;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Parry")
	bool bCanParry;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Parry")
	int32 ParryRand;

	UFUNCTION(BlueprintCallable)
	bool SwordTrace();
	UFUNCTION(BlueprintCallable)
	void SwordHitLocRotCalc(float Alpha, AActor* Enemy,FVector TraceEnd,int RangeHit);
	UFUNCTION(BlueprintCallable)
	void SwordHitFinish();

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "SwordCombat")
	bool bCanMeleeHit;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "SwordCombat")
	float DistanceToHit;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "SwordCombat")
	FVector ActorLocationHit;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "SwordCombat")
	FVector HitTraceStart;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "SwordCombat")
	FVector HitTraceEnd;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "SwordCombat")
	AActor* EnemyToHit;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "SwordCombat")
	int HitAnimInt;


	//Rifle Properties
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Rifle")
	FTimerHandle PrimaryAttackTimerHandle;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Rifle")
	bool bCanAutoFire;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Rifle")
	float RifleFireRate;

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


	void StartMainWeaponChoose();
	void StopMainWeaponChoose();

	UFUNCTION(BlueprintCallable)
	void StartPrimaryAttackWeapon();
	UFUNCTION(BlueprintCallable)
	void StopPrimaryAttackWeapon();
	UFUNCTION()
	void StartFireTimer();
	UFUNCTION()
	void AutoFireRest();


	UFUNCTION(BlueprintCallable)
	void Reload();

	UFUNCTION(BlueprintCallable)
	void StartOptionalWeapon();
	UFUNCTION(BlueprintCallable)
	void StopOptionalWeapon();

	UFUNCTION(BlueprintCallable)
	void UpdateSwordAttributes();
};
