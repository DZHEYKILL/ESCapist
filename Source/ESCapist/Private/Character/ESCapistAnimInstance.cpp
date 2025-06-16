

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
		Velocity = ESCapist->GetVelocity();
		Velocity.Z = 0;
		Speed = Velocity.Size();

		//Foots Positions
		RightFoot = ESCapist->GetMesh()->GetBoneLocation("RightFoot");
		LeftFoot = ESCapist->GetMesh()->GetBoneLocation("LeftFoot");

		//Head Movement
		LookYaw = ESCapist->LookYaw;
		LookPitch = ESCapist->LookPitch;

		//Sprint
		bisSprint = ESCapist->bisSprint;

		//Jump
		bIsInAir = ESCapist->bIsInAir;
		ZVelocity = ESCapist->GetVelocity().Z;
		bIsCanBackFlip = ESCapist->bIsCanBackFlip;
	
		//Angle Between Actor & Input
		FVector ForwardVector = ESCapist->GetActorForwardVector();
		FVector InputVector = ESCapist->GetCharacterMovement()->GetLastInputVector();

		FVector Cross = FVector::CrossProduct(ForwardVector, InputVector);
		Direction = FMath::RadiansToDegrees(FMath::Atan2(Cross.Z, FVector::DotProduct(ForwardVector, InputVector)));

		bisLeftWallRun = ESCapist->bisLeftWall;
		bisRightWallRun = ESCapist->bisRightWall;

		bIsJump = ESCapist->bIsJump;
		
		//Cover 
		StartCover = ESCapist->bCanCover;
		Covering = ESCapist->bIsCovering;

		//WorkBench
		bisWorkOnBench = ESCapist->bisWorkOnBench;
		bPutWeaponOnTable = ESCapist->bPutWeaponOnTable;

		//Weapon
		FVector LocalVelocity = UKismetMathLibrary::InverseTransformDirection(ESCapist->GetActorTransform(), Velocity);
		ForwardBackDirection = LocalVelocity.X;
		RightLeftDirection = LocalVelocity.Y;

		bIsMainWeaponChoose = ESCapist->bisMainWeaponChoose;
		bIsOptionalAttack = ESCapist->bisOptionalAttack;
		bIsPrimaryAttck = ESCapist->bisPrimaryAttack;
		bCanParry = ESCapist->bCanParry;
		ParryRand = ESCapist->ParryRand;

		if (ESCapist->ActorMainWeapon)
		{
			WeaponType = ESCapist->ActorMainWeapon->WeaponType;
			bReload = ESCapist->ActorMainWeapon->bReload;
			Ammo = ESCapist->ActorMainWeapon->Ammo;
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
