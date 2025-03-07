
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

	//Look Around
	UPROPERTY(BlueprintReadOnly, Category = "AimOffset")
	float LookYaw;
	UPROPERTY(BlueprintReadOnly, Category = "AimOffset")
	float LookPitch;

	//
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float Direction;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FVector Test;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float Speed;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool bIsInAir;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool bIsAccelerating;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	float MovementOffset;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	bool bAimingAnim;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	bool bFireAnim;
};
