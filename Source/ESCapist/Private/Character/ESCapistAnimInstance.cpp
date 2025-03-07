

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
		//SetDefaultValues
		FVector Velocity = ESCapist->GetVelocity();
		Velocity.Z = 0;
		Speed = Velocity.Size();

		bIsInAir = ESCapist->GetCharacterMovement()->IsFalling();

		RightFoot = ESCapist->GetMesh()->GetBoneLocation("RightFoot");
		LeftFoot = ESCapist->GetMesh()->GetBoneLocation("LeftFoot");

		ActorLocation = ESCapist->GetActorLocation();

		FRotator ControlRot = ESCapist->GetControlRotation();
		FRotator ActorRot = ESCapist->GetActorRotation();
		FRotator DeltaRot = UKismetMathLibrary::NormalizedDeltaRotator(ControlRot, ActorRot);

		LookYaw = DeltaRot.Yaw;



		//Direction = CalculateDirection(ESCapist->GetVelocity(), ESCapist->GetActorRotation());
		
		if (Speed == 0.0f)
		{
			Direction = 0.0f;
		}
		else
		{
		FVector ForwardVector = ESCapist->GetActorForwardVector();
		FVector InputVector = ESCapist->GetCharacterMovement()->GetLastInputVector();
		/*
		Test = InputVector;
		Direction = FMath::RadiansToDegrees(FMath::Acos(FVector::DotProduct(ForwardVector, InputVector)));
		*/
		FVector Cross = FVector::CrossProduct(ForwardVector, InputVector);
		Direction = FMath::RadiansToDegrees(FMath::Atan2(Cross.Z, FVector::DotProduct(ForwardVector, InputVector)));


		}
	}

}

void UESCapistAnimInstance::NativeInitializeAnimation()
{
	if (ESCapist == nullptr)
	{
		ESCapist = Cast<AESCapistChar>(TryGetPawnOwner());
	}
}
