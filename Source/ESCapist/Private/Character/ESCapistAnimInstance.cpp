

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

	}

}

void UESCapistAnimInstance::NativeInitializeAnimation()
{
	if (ESCapist == nullptr)
	{
		ESCapist = Cast<AESCapistChar>(TryGetPawnOwner());
	}
}
