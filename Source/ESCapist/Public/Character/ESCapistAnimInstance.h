
#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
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
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float ZVelocity;


	//Look Around
	UPROPERTY(BlueprintReadOnly, Category = "AimOffset")
	float LookYaw;
	UPROPERTY(BlueprintReadOnly, Category = "AimOffset")
	float LookPitch;

	//
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float Direction;
	
	//WallRunning
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool bisLeftWallRun;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool bisRightWallRun;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float Speed;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool bIsInAir;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool bIsJump;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool bisSprint;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	bool bIsCanBackFlip;

	//Weapon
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
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	bool bReload;
};
