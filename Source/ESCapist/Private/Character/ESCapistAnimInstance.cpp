

#include "Character/ESCapistAnimInstance.h"
#include "Character/ESCapistChar.h"
#include "GameFramework/CharacterMovementComponent.h"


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
	}

}

void UESCapistAnimInstance::NativeInitializeAnimation()
{
	if (ESCapist == nullptr)
	{
		ESCapist = Cast<AESCapistChar>(TryGetPawnOwner());
	}
}
