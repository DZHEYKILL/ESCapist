
#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "Weapon/BaseWeapon.h"
#include "ESCapistAnimInstance.generated.h"




UCLASS()
class ESCAPIST_API UESCapistAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
public:
	UFUNCTION(BluePrintCallable)
	void UpdateAnimationProperties(float DeltaTime);
	virtual void NativeInitializeAnimation() override;
	

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	class AESCapistChar* ESCapist;


	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FVector ActorLocation;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FVector RightFoot;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FVector LeftFoot;

	//Movement
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float Direction;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FVector Velocity;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float ZVelocity;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float Speed;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float JogSpeed;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool bIsInAir;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool bIsJump;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool bisSprint;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	bool bIsCanBackFlip;

	//Cover 
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool StartCover;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool Covering;
	//Look Around
	UPROPERTY(BlueprintReadOnly, Category = "AimOffset")
	float LookYaw;
	UPROPERTY(BlueprintReadOnly, Category = "AimOffset")
	float LookPitch;

	
	//WallRunning
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool bisLeftWallRun;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool bisRightWallRun;

	//WorkBench 
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "WorkBench")
	bool bisWorkOnBench;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "WorkBench")
	bool bPutWeaponOnTable;

	//Weapon
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	EWeaponType WeaponType;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	float ForwardBackDirection;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	float RightLeftDirection;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	bool bAimRotateLeft;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	bool bAimRotateRight;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	bool bIsMainWeaponChoose;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	bool bIsOptionalAttack;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	bool bIsPrimaryAttck;

	//Rifle
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	bool bReload;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	float Ammo;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	float FireRate;

	//Sword
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	float BlendWeightSword;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	bool bCanParry;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	int32 ParryRand;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	bool bCanMeleeHit;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	int HitAnimInt;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	float DistanceToHit;
};
