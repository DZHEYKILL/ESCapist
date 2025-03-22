

#include "Character/ESCapistAnimInstance.h"
#include "Character/ESCapistChar.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"


void UESCapistAnimInstance::UpdateAnimationProperties(float DeltaTime)
{
	if (ESCapist == nullptr)
	{
		ESCapist = Cast<AESCapistChar>(TryGetPawnOwner());
	}

	if (ESCapist)
	{
		ActorLocation = ESCapist->GetActorLocation();

		//Velocity X/Y
		FVector Velocity = ESCapist->GetVelocity();
		Velocity.Z = 0;
		Speed = Velocity.Size();

		//Foots Positions
		RightFoot = ESCapist->GetMesh()->GetBoneLocation("RightFoot");
		LeftFoot = ESCapist->GetMesh()->GetBoneLocation("LeftFoot");

		//Head Movement
		FRotator ControlRot = ESCapist->GetControlRotation();
		FRotator ActorRot = ESCapist->GetActorRotation();
		FRotator DeltaRot = UKismetMathLibrary::NormalizedDeltaRotator(ControlRot, ActorRot);
		LookYaw = DeltaRot.Yaw;

		//Sprint
		bisSprint = ESCapist->bisSprint;

		//Jump
		bIsInAir = ESCapist->bIsInAir;
		ZVelocity = ESCapist->GetVelocity().Z;

		//Direction = CalculateDirection(ESCapist->GetVelocity(), ESCapist->GetActorRotation());
		/*
		
		if (Speed == 0.0f)
		{
			Direction = 0.0f;
		}
		else
		{
		*/
		//Angle Between Actor & Input
		FVector ForwardVector = ESCapist->GetActorForwardVector();
		FVector InputVector = ESCapist->GetCharacterMovement()->GetLastInputVector();

		FVector Cross = FVector::CrossProduct(ForwardVector, InputVector);
		Direction = FMath::RadiansToDegrees(FMath::Atan2(Cross.Z, FVector::DotProduct(ForwardVector, InputVector)));

		bisLeftWallRun = ESCapist->bisLeftWall;
		bisRightWallRun = ESCapist->bisRightWall;

		bIsJump = ESCapist->bIsJump;
		//}
	}

}

void UESCapistAnimInstance::NativeInitializeAnimation()
{
	if (ESCapist == nullptr)
	{
		ESCapist = Cast<AESCapistChar>(TryGetPawnOwner());
	}
}
