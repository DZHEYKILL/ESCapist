// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/ESCapistChar.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Engine/StaticMeshActor.h"
#include "Weapon/BaseWeapon.h"
#include "GameFramework/Actor.h"
#include "Kismet/KismetMathLibrary.h"
#include "Math/UnrealMathUtility.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AESCapistChar::AESCapistChar()
{
	//  VARIABLES  //

	//Movement
	bIsCanMove = true;
	WalkSpeed = 180.0f;
	SprintSpeed = 540.0f;

	//Weapon
	bisMainWeaponChoose = false;
	bCanAutoFire = true;

	//Abilities
	SlowMotionDuration = 2.0f;

	//Components
	SpringArm = CreateDefaultSubobject<USpringArmComponent>("SpringArm");
	SpringArm->SetupAttachment(GetMesh(),TEXT("CameraSocket"));
	SpringArm->SocketOffset = DefaultSocketOffset;
	SpringArm->bUsePawnControlRotation = true;
	bUseControllerRotationYaw = false;


	Camera = CreateDefaultSubobject<UCameraComponent>("Camera");
	Camera->SetupAttachment(SpringArm);

	//PostProccess

	SlowMoPostProcessSettings.bOverride_VignetteIntensity = true;
	SlowMoPostProcessSettings.VignetteIntensity = 0.6f;
	SlowMoPostProcessSettings.bOverride_ColorSaturation = true;
	SlowMoPostProcessSettings.ColorSaturation = FVector4(0.5f, 0.5f, 0.8f, 1.0f);

	SlowMoPostProcessSettings.bOverride_SceneColorTint = true;
	//SlowMoPostProcessSettings.SceneColorTint = FLinearColor(1.0f, 1.0f, 1.5f);

	SlowMoPostProcessSettings.bOverride_MotionBlurAmount = true;
	SlowMoPostProcessSettings.MotionBlurAmount = 1.0f;
	SlowMoPostProcessSettings.bOverride_MotionBlurMax = true;
	SlowMoPostProcessSettings.MotionBlurMax = 100.0f;
	SlowMoPostProcessSettings.bOverride_MotionBlurPerObjectSize = true;
	SlowMoPostProcessSettings.MotionBlurPerObjectSize = 100.0f;

	CharacterMovement = GetCharacterMovement();
	CharacterMovement->bOrientRotationToMovement = true;
	CharacterMovement->MaxWalkSpeed = WalkSpeed;
	CharacterMovement->MaxAcceleration = 500.0f;
	CharacterMovement->BrakingDecelerationWalking = 800.0f;
	CharacterMovement->BrakingFriction = 0.4f;
	CharacterMovement->JumpZVelocity = 560.0f;
	CharacterMovement->AirControlBoostMultiplier = 0.1f;
	CharacterMovement->RotationRate = FRotator(0.0f,240.0f,0.0f);

	

}

// Called when the game starts or when spawned
void AESCapistChar::BeginPlay()
{
	Super::BeginPlay();


	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;
	SpawnParams.Instigator = GetInstigator();

	ActorMainWeapon = GetWorld()->SpawnActor<ABaseWeapon>(
		RefMainWeapon,
		GetActorLocation(),
		GetActorRotation(),
		SpawnParams);

	if (ActorMainWeapon)
	{
		RifleFireRate = ActorMainWeapon->FireRate;
		//ActorMainWeapon->WeaponName + FString("_SpineSocket");

		ActorMainWeapon->AttachToComponent(
				GetMesh(), 
				FAttachmentTransformRules(EAttachmentRule::SnapToTarget, 
				EAttachmentRule::SnapToTarget, 
				EAttachmentRule::KeepRelative, 
				true), 
				FName(ActorMainWeapon->WeaponName + FString("_SpineSocket")));
	}
	else
	{
		ActorMainWeapon = GetWorld()->SpawnActor<ABaseWeapon>(
			RefMainWeapon,
			GetActorLocation(),
			GetActorRotation(),
			SpawnParams);
	}

	
}

// Called every frame
void AESCapistChar::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	DeltaTimeVar = DeltaTime;

	bIsInAir = CharacterMovement->IsFalling();


	
	//leftWall
	if (!bisRightWall)
	{
	bisLeftWall = WallRunningSystem(-90.0f, 90.0f, 4.0f, 250.0f);
	}
	//RightWall
	if (!bisLeftWall)
	{
	bisRightWall = WallRunningSystem(90.0f, -90.0f, 4.0f, 250.0f);
	}

}

// Called to bind functionality to input
void AESCapistChar::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	PlayerInputComponent->BindAxis("MoveForward", this, &AESCapistChar::MoveForward);
	PlayerInputComponent->BindAxis("MoveRight", this, &AESCapistChar::MoveRight);

	PlayerInputComponent->BindAxis("LookUp", this, &AESCapistChar::LookUp);
	PlayerInputComponent->BindAxis("Turn", this, &AESCapistChar::Turn);

	PlayerInputComponent->BindAction("Jump", IE_Pressed, this, &AESCapistChar::JumpStart);
	PlayerInputComponent->BindAction("Jump", IE_Released, this, &AESCapistChar::JumpStop);

	PlayerInputComponent->BindAction("Sprint", IE_Pressed, this, &AESCapistChar::SprintStart);
	PlayerInputComponent->BindAction("Sprint", IE_Released, this, &AESCapistChar::SprintStop);

	PlayerInputComponent->BindAction("Interaction", IE_Pressed, this, &AESCapistChar::Interact);

	PlayerInputComponent->BindAction("PrimaryAttack", IE_Pressed, this, &AESCapistChar::StartPrimaryAttackWeapon);
	PlayerInputComponent->BindAction("PrimaryAttack", IE_Released, this, &AESCapistChar::StopPrimaryAttackWeapon);

	PlayerInputComponent->BindAction("MainWeaponChoose", IE_Pressed, this, &AESCapistChar::StartMainWeaponChoose);
	PlayerInputComponent->BindAction("MainWeaponChoose", IE_Released, this, &AESCapistChar::StopMainWeaponChoose);

	PlayerInputComponent->BindAction("Reload", IE_Pressed, this, &AESCapistChar::Reload);
	PlayerInputComponent->BindAction("Reload", IE_Released, this, &AESCapistChar::Reload);
	
}

void AESCapistChar::MoveForward(float AxisValue)
{
	if (AxisValue != 0.0f && bIsCanMove && !bCanWallRun) {

	FRotator ControlRotation = Controller->GetControlRotation();
	FVector ForwardVector = FRotationMatrix(ControlRotation).GetUnitAxis(EAxis::X);
	ForwardVector.Z = 0.0f;
	ForwardVector.Normalize();

	AddMovementInput(ForwardVector, AxisValue);
	}

}

void AESCapistChar::MoveRight(float AxisValue)
{
	if (AxisValue != 0.0f && bIsCanMove && !bCanWallRun)
	{
		FRotator ControlRotation = Controller->GetControlRotation();
		FVector RightVector = FRotationMatrix(ControlRotation).GetUnitAxis(EAxis::Y);

		RightVector.Z = 0.0f;
		RightVector.Normalize();
		AddMovementInput(RightVector, AxisValue);
	}
}

void AESCapistChar::LookUp(float AxisValue)
{
	AddControllerYawInput(AxisValue);

	GetControlRotation();
	GetActorRotation();
	FRotator DeltaForAim = UKismetMathLibrary::NormalizedDeltaRotator(GetControlRotation(), GetActorRotation());
	LookYaw = FMath::RoundToFloat(DeltaForAim.Yaw);

	if (bisOptionalAttack && bisMainWeaponChoose && ActorMainWeapon->WeaponType == EWeaponType::Gun)
	{
		if (!bIsInAir)
		{
			CharacterMovement->bUseControllerDesiredRotation = true;
			CharacterMovement->bOrientRotationToMovement = false;
			CharacterMovement->MaxWalkSpeed = WalkSpeed;
		}
		if (LookYaw > 90.0f && bIsInAir)
		{
			bAimRotateRight = true;
			CharacterMovement->bUseControllerDesiredRotation = true;
			CharacterMovement->bOrientRotationToMovement = false;
		}
		if (LookYaw < -90.0f && bIsInAir)
		{
			bAimRotateLeft = true;
			CharacterMovement->bUseControllerDesiredRotation = true;
			CharacterMovement->bOrientRotationToMovement = false;
		}
		if (LookYaw == 0.0 && bIsInAir)
		{

			bAimRotateRight = false;
			bAimRotateLeft = false;
			CharacterMovement->bUseControllerDesiredRotation = false;
			CharacterMovement->bOrientRotationToMovement = true;

		}
	}

	
}

void AESCapistChar::Turn(float AxisValue)
{
	AddControllerPitchInput(AxisValue);

	GetControlRotation();
	GetActorRotation();
	FRotator DeltaForAim = UKismetMathLibrary::NormalizedDeltaRotator(GetControlRotation(), GetActorRotation());
	LookPitch = FMath::RoundToFloat(DeltaForAim.Pitch);

}

void AESCapistChar::JumpStart()
{


	//BackFlip
	FVector Start = GetActorLocation() + GetActorForwardVector() * 150.0f;
	FVector DownVector = GetActorUpVector() * -500.0f;
	FVector End = Start + DownVector;

	FHitResult HitResult;

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);

	bool bHit = GetWorld()->LineTraceSingleByChannel(
	HitResult,
	Start,
	End,
	ECC_Visibility,
	QueryParams);

		if (!HitResult.bBlockingHit)
		{
				bIsCanBackFlip  = true;
		}
		else
		{
				bIsCanBackFlip = false;
		}
	
	Jump();
	bIsJump = true;

}

void AESCapistChar::JumpStop()
{
	StopJumping();
	bIsJump = false;
}

void AESCapistChar::SprintStart()
{

	if (bIsCanMove)
	{
		CharacterMovement->MaxWalkSpeed = SprintSpeed;
		bisSprint = true;

	}

	

}

void AESCapistChar::SprintStop()
{
	if (bIsCanMove)
	{

		CharacterMovement->MaxWalkSpeed = WalkSpeed;
		bisSprint = false;


	}
}

void AESCapistChar::SlowMotion(float Alpha)
{

	float DelayLerp = FMath::Lerp(1.0f, 0.3f, Alpha);
	float PostProccessLerp = FMath::Lerp(0.0f, 1.0f, Alpha);

	GetWorld()->GetWorldSettings()->SetTimeDilation(DelayLerp);
	UGameplayStatics::SetGlobalPitchModulation(GetWorld(), DelayLerp, 0.0f);

	Camera->PostProcessSettings = SlowMoPostProcessSettings;

	Camera->SetPostProcessBlendWeight(PostProccessLerp);

}

void AESCapistChar::Blink(float Alpha)
{
	GetActorLocation();
	CharacterMovement->GetLastInputVector() * 30.0f;

	FVector NewLoc = FMath::Lerp(GetActorLocation(), CharacterMovement->GetLastInputVector() * 30.0f + GetActorLocation(), Alpha);

	SetActorLocation(NewLoc);

}

void AESCapistChar::StartMainWeaponChoose()
{
	//bisMainWeaponChoose = true;
}

void AESCapistChar::StopMainWeaponChoose()
{
	//bisMainWeaponChoose = false;
}

void AESCapistChar::StartPrimaryAttackWeapon()
{
	if (bisOptionalAttack && !GetWorld()->GetTimerManager().IsTimerActive(PrimaryAttackTimerHandle) && !ActorMainWeapon->bReload)
	{
		
		bisPrimaryAttack = true;
		StartFireTimer();

	}
	
}

void AESCapistChar::StopPrimaryAttackWeapon()
{
	bisPrimaryAttack = false;
	
}

void AESCapistChar::StartFireTimer()
{
	if (bCanAutoFire && !ActorMainWeapon->bReload)
	{
		bCanAutoFire = false;

		ActorMainWeapon->PrimaryAttack();

		AddControllerPitchInput(ActorMainWeapon->Recoil);
		AddControllerYawInput(FMath::RandRange(ActorMainWeapon->Recoil, ActorMainWeapon->Recoil * -1.0f));

		GetWorld()->GetTimerManager().SetTimer(
			PrimaryAttackTimerHandle,
			this,
			&AESCapistChar::AutoFireRest,
			ActorMainWeapon->FireRate);
	}

}

void AESCapistChar::AutoFireRest()
{
	bCanAutoFire = true;

	
	

	if (bisPrimaryAttack)
	{
		StartFireTimer();
	}

}

void AESCapistChar::Reload()
{
	ActorMainWeapon->Reload();
}

//BP Function
void AESCapistChar::StartOptionalWeapon()
{

	if (bisMainWeaponChoose && ActorMainWeapon->WeaponType == EWeaponType::Gun)
	{
		
		ActorMainWeapon->Optional();
		bisOptionalAttack = true;
		
		
		
	};

	if (bisMainWeaponChoose && ActorMainWeapon->WeaponType == EWeaponType::Melee)
	{
		
		///////

	}

}

//BP Function
void AESCapistChar::StopOptionalWeapon()
{
	bisOptionalAttack = false;


	if (bisMainWeaponChoose && ActorMainWeapon->WeaponType == EWeaponType::Gun)
	{
		
		//bUseControllerRotationYaw = false;
		CharacterMovement->bUseControllerDesiredRotation = false;
		CharacterMovement->bOrientRotationToMovement = true;
		
	}


}

void AESCapistChar::Interact()
{
	FHitResult Hit;
	FVector Start = GetActorLocation();
	FVector End = Start + GetActorForwardVector() * 200.f;

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	// Рисуем линию трассировки
	DrawDebugLine(GetWorld(), Start, End, FColor::Green, false, 2.0f, 0, 2.0f);

	// Выполняем трассировку
	if (GetWorld()->LineTraceSingleByChannel(
		Hit, 
		Start, 
		End, 
		ECC_Visibility, 
		Params))
	{
		AActor* HitActor = Hit.GetActor();
		if (HitActor && HitActor->Implements<UInteractable>())
		{
			// Вызываем правильный метод через Execute_Interact
			IInteractable::Execute_Interact(HitActor, this);
		}
	}
}

bool AESCapistChar::WallRunningSystem(float TraceDrct, float LaunchDrct, float RightLeftVelocity, float LaunchVelocity)
{
	bCanWallRun = false;

	if (bIsInAir)
	{
		FVector Start = GetActorLocation();
		FVector RightVector = GetActorRightVector();
		FVector End = Start + (RightVector * TraceDrct);

		FHitResult HitResult;

		FCollisionQueryParams QueryParams;
		QueryParams.AddIgnoredActor(this);

		bool bHit = GetWorld()->LineTraceSingleByChannel(
			HitResult,     
			Start,          
			End,             
			ECC_Visibility,   
			QueryParams     
		);

		

		if (AActor* HitActor = HitResult.GetActor())
		{

			bCanWallRun = HitActor->IsA(AStaticMeshActor::StaticClass()) && bHit && bIsInAir && CharacterMovement->Velocity.Z <= 200.0f;

			if (bCanWallRun)
			{

				FVector WallNormal = HitResult.ImpactNormal;
				FVector WallLocation = HitResult.ImpactPoint;

				FRotator Rotation = WallNormal.Rotation();
				float fYawWallRun = Rotation.Yaw + TraceDrct;
				FRotator FixWallRunZ = FRotator(0.0f, fYawWallRun, 0.0f);
				SetActorRotation(FixWallRunZ);

				float DistanceToWall = 70.0f;
				FVector DistanceToWallVector =  WallLocation + WallNormal * DistanceToWall;
				FVector NewLocation = FVector(DistanceToWallVector.X, DistanceToWallVector.Y, GetActorLocation().Z);
				SetActorLocation(NewLocation);

				FVector WallRunVelocity = GetActorForwardVector() * 500;
				CharacterMovement->GravityScale = 0.3f;
				CharacterMovement->Velocity = FVector(WallRunVelocity.X, WallRunVelocity.Y, CharacterMovement->Velocity.Z);

				if (bIsJump )
				{
					FVector LaunchMath = GetActorRightVector() * RightLeftVelocity * LaunchDrct + GetActorForwardVector();
					FVector Launch = FVector(LaunchMath.X, LaunchMath.Y, LaunchVelocity);
					LaunchCharacter(Launch, false, false);
				}
			}
		}
		if (!bCanWallRun)
		{
			CharacterMovement->GravityScale = 1.0f;
			//DrawDebugLine(GetWorld(), Start, End, FColor::Green, false, 2.0f, 0, 2.0f);
		}

		return bCanWallRun;
	}

	return bCanWallRun;

}

