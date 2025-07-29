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
#include "Enemy/BaseEnemy.h"
#include "GameFramework/DamageType.h" 

// Sets default values
AESCapistChar::AESCapistChar()
{
	//  VARIABLES  //

	HitPoints = 100.0f;

	//Movement
	bIsCanMove = true;
	WalkSpeed = 180.0f;
	SprintSpeed = 550.0f;
	JumpVelocity = 550.0f;
	AimAssistStrength = 20.0f;
	bAimAssist = false;

	//Weapon
	bisMainWeaponChoose = false;
	bCanAutoFire = true;
	bisWorkOnBench = false;
	bPutWeaponOnTable = false;

	//Abilities
	SlowMotionDuration = 2.0f;
	SlowMotionCoolDownf = 5.0f;


	
	//Components
	SpringArm = CreateDefaultSubobject<USpringArmComponent>("SpringArm");
	SpringArm->SetupAttachment(GetMesh(),TEXT("CameraSocket"));
	SpringArm->SocketOffset = DefaultSocketOffset;
	SpringArm->bUsePawnControlRotation = true;
	bUseControllerRotationYaw = false;


	Camera = CreateDefaultSubobject<UCameraComponent>("Camera");
	Camera->SetupAttachment(SpringArm);

	DefaultFov = 80.0f;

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

	//CharacterMovement
	CharacterMovement = GetCharacterMovement();
	CharacterMovement->bOrientRotationToMovement = true;
	CharacterMovement->MaxWalkSpeed = WalkSpeed;
	CharacterMovement->JumpZVelocity = JumpVelocity;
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

	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (PC)
	{
		CameraManager = PC->PlayerCameraManager;
	}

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

		UpdateSwordAttributes();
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

	FovScale = CharacterMovement->Velocity.Size() > 400.0f;
	
	AimAssist();
	/*
	
	if (this && !IsPendingKill())
	{
		OnTakePointDamage.AddDynamic(this, &AESCapistChar::OnMyPointDamage);
	}
	
	*/

	//leftWall
	if (!bisRightWall)
	{

		bisLeftWall = WallRunningSystem(-90.0f, 80.0f, 4.0f, JumpVelocity);
		
	}
	//RightWall
	if (!bisLeftWall)
	{

		bisRightWall = WallRunningSystem(90.0f, -80.0f, 4.0f, JumpVelocity);
			
	}
	
	/*
		CoveringSystem();
	
	*/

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

	//PlayerInputComponent->BindAction("PrimaryAttack", IE_Pressed, this, &AESCapistChar::StartPrimaryAttackWeapon);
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
	AddControllerPitchInput(AxisValue);

	GetControlRotation();
	GetActorRotation();
	FRotator DeltaForAim = UKismetMathLibrary::NormalizedDeltaRotator(GetControlRotation(), GetActorRotation());
	LookYaw = FMath::RoundToFloat(DeltaForAim.Yaw);

	
}

void AESCapistChar::Turn(float AxisValue)
{
	AddControllerYawInput(AxisValue);

	GetControlRotation();
	GetActorRotation();
	FRotator DeltaForAim = UKismetMathLibrary::NormalizedDeltaRotator(GetControlRotation(), GetActorRotation());
	LookPitch = FMath::RoundToFloat(DeltaForAim.Pitch);

	if (bisOptionalAttack && bisMainWeaponChoose)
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

void AESCapistChar::JumpStart()
{
	if (!bInSafeZone)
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
		/*
	if (!HitResult.bBlockingHit)
			{
					bIsCanBackFlip  = true;
			}
			else
			{
					bIsCanBackFlip = false;
			}
		
		*/
		CharacterMovement->JumpZVelocity = JumpVelocity;
		Jump();
		bIsJump = true;
		bRandomBool = FMath::RandBool();
	}


	

}

void AESCapistChar::JumpStop()
{
	StopJumping();
	bIsJump = false;
}

void AESCapistChar::SprintStart()
	{

		if (bIsCanMove && !bInSafeZone)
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
	if (!bInSafeZone)
	{
		float DelayLerp = FMath::Lerp(1.0f, 0.3f, Alpha);
		float PostProccessLerp = FMath::Lerp(0.0f, 1.0f, Alpha);

		GetWorld()->GetWorldSettings()->SetTimeDilation(DelayLerp);
		UGameplayStatics::SetGlobalPitchModulation(GetWorld(), DelayLerp, 0.0f);

		Camera->PostProcessSettings = SlowMoPostProcessSettings;

		Camera->SetPostProcessBlendWeight(PostProccessLerp);

	}

}

void AESCapistChar::Blink(float Alpha)
{
	if (!bInSafeZone)
	{
		GetActorLocation();
		CharacterMovement->GetLastInputVector() * 30.0f;

		FVector NewLoc = FMath::Lerp(GetActorLocation(), CharacterMovement->GetLastInputVector() * 30.0f + GetActorLocation(), Alpha);

		SetActorLocation(NewLoc);

	}

}

bool AESCapistChar::SwordTrace()
{
	if (bisMainWeaponChoose)
	{

		CameraManager->GetCameraLocation();
		CameraManager->GetActorForwardVector()*250;

		HitTraceStart = CameraManager->GetCameraLocation() + CameraManager->GetActorForwardVector() * 250;
		HitTraceEnd = HitTraceStart + CameraManager->GetActorForwardVector() * 350;
		float Radius = 25.0f;


		FCollisionQueryParams QueryParams;
		QueryParams.AddIgnoredActor(this); // Игнорировать самого себя (если нужно)
		QueryParams.bTraceComplex = false; // или true, если нужно более точное попадание

		FHitResult Hit;

		bool bHit = GetWorld()->SweepSingleByChannel(
			Hit,
			HitTraceStart,
			HitTraceEnd,
			FQuat::Identity,
			ECC_Visibility,
			FCollisionShape::MakeSphere(Radius),
			QueryParams);

		if (bHit && Hit.GetActor()->IsA(ABaseEnemy::StaticClass()))
		{
			bCanMeleeHit = true;
			DistanceToHit = Hit.Distance;
			HitAnimInt = FMath::RandRange(0, 2);
			ActorLocationHit = GetActorLocation();
			EnemyToHit = Hit.GetActor();

			GetCharacterMovement()->DisableMovement();

			if (DistanceToHit > 100.0f)
			{
				return true;
			}
			else
			{
				
				GetCharacterMovement()->SetMovementMode(MOVE_Walking);

				UGameplayStatics::ApplyPointDamage(
					Hit.GetActor(),         
					100.0f,            
					GetActorLocation() + GetActorForwardVector() * 500, 
					Hit,    
					GetController(), 
					ActorMainWeapon,   
					UDamageType::StaticClass());
				return false;
			}


		};



	}
	return false;
}

void AESCapistChar::SwordHitLocRotCalc(float Alpha, AActor* Enemy, FVector TraceEnd, int RangeHit)
{
	FVector AVector = ActorLocationHit;
	FVector BVector = Enemy->GetActorLocation() - TraceEnd;
	BVector.Normalize(1.0f);
	BVector = BVector * RangeHit;
	BVector = FVector(BVector.X, BVector.Y, 0.0f);
	BVector = Enemy->GetActorLocation() - BVector;

	SetActorLocation(FMath::Lerp(AVector, BVector, Alpha));

	FRotator TargetRot = UKismetMathLibrary::FindLookAtRotation(GetActorLocation(), HitTraceEnd);

	SetActorRotation(FMath::Lerp(GetActorRotation(), TargetRot,Alpha));
}

void AESCapistChar::SwordHitFinish()
{
	bCanMeleeHit = false;
	GetCharacterMovement()->SetMovementMode(MOVE_Walking);

	FHitResult HitResult;
	HitResult.ImpactPoint = EnemyToHit->GetActorLocation(); 

	UGameplayStatics::ApplyPointDamage(
		EnemyToHit,
		100.0f,
		GetActorForwardVector(),   
		HitResult,
		GetController(),
		ActorMainWeapon,
		UDamageType::StaticClass());
	
	
}





void AESCapistChar::OnMyPointDamage(
	AActor* DamagedActor, 
	float Damage, 
	AController* InstigatedBy, 
	FVector HitLocation, 
	UPrimitiveComponent* FHitComponent, 
	FName BoneName, 
	FVector ShotFromDirection, 
	const UDamageType* DamageType, 
	AActor* DamageCauser)
{
	HitPoints = HitPoints - Damage;
	if (HitPoints <= 0.0f)
	{
		//Pause game / red screen / add widget
	}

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
	if (bisMainWeaponChoose && !bInSafeZone)
	{

		switch (ActorMainWeapon->WeaponType)
		{
		case  EWeaponType::Gun:

			if (bisOptionalAttack && !GetWorld()->GetTimerManager().IsTimerActive(PrimaryAttackTimerHandle) && 
				!ActorMainWeapon->bReload && 
				 ActorMainWeapon->Ammo != 0.0f &&
				ActorMainWeapon->ClipInt != -1)
			{

				bisPrimaryAttack = true;
				StartFireTimer();

			}
			break;

		case EWeaponType::Melee:

			if (bisMainWeaponChoose)
			{
			
				bisPrimaryAttack = true;
				ActorMainWeapon->PrimaryAttack();
			}
			break;
		default:
			break;
		}
	
	}
}

void AESCapistChar::StopPrimaryAttackWeapon()
{
	bisPrimaryAttack = false;
	
}

void AESCapistChar::StartFireTimer()
{
	if (bCanAutoFire && !ActorMainWeapon->bReload && ActorMainWeapon->Ammo != 0.0f)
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

	
	

	if (bisPrimaryAttack && ActorMainWeapon->Ammo != 0.0f)
	{
		StartFireTimer();
	}
	else
	{
		bisPrimaryAttack = false;
		//Reload();
	}

}

void AESCapistChar::Reload()
{
	if (ActorMainWeapon->WeaponType == EWeaponType::Gun && ActorMainWeapon->ClipInt != -1)
	{
		ActorMainWeapon->Reload();

	}
}

void AESCapistChar::StartOptionalWeapon()
{
	if (bisMainWeaponChoose && !bInSafeZone)
	{
		switch (ActorMainWeapon->WeaponType)
		{
		case  EWeaponType::Gun:

			ActorMainWeapon->Optional();
			bisOptionalAttack = true;

			ZoomCamera = true;
			RightViewPoint = false;
			break;

		case EWeaponType::Melee:

			bisOptionalAttack = true;
			ActorMainWeapon->Optional();
			ZoomCamera = true;
			RightViewPoint = false;

			if (ParryBoxRef && GetWorld())
			{
				FActorSpawnParameters SpawnParams;
				SpawnParams.Owner = this;
				SpawnParams.Instigator = GetInstigator();

				FVector SpawnLocation = GetActorLocation() + GetActorForwardVector() * 50.0f;

				ParryBoxActor = GetWorld()->SpawnActor<AActor>(
					ParryBoxRef,
					SpawnLocation,
					GetActorRotation(),
					SpawnParams);

				if (ParryBoxActor)
				{
					ParryBoxActor->AttachToComponent(GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, FName("Parry_Socket"));
				}
			}

			break;
		default:
			break;
		}

	}

}

void AESCapistChar::StopOptionalWeapon()
{
	bisOptionalAttack = false;

	switch (ActorMainWeapon->WeaponType)
	{
	case  EWeaponType::Gun:

		
		CharacterMovement->bUseControllerDesiredRotation = false;
		CharacterMovement->bOrientRotationToMovement = true;

		ZoomCamera = false;
		break;

	case EWeaponType::Melee:

		CharacterMovement->bUseControllerDesiredRotation = false;
		CharacterMovement->bOrientRotationToMovement = true;

		ZoomCamera = false;

		if (ParryBoxActor)
		{
			ParryBoxActor->Destroy();
		}

		break;
	default:
		break;
	}

}

void AESCapistChar::UpdateSwordAttributes()
{
	if (ActorMainWeapon->WeaponType == EWeaponType::Melee)
	{
		SprintSpeed = SprintSpeed + ActorMainWeapon->SpintBuff;
		JumpVelocity = JumpVelocity + ActorMainWeapon->JumpBuff;
	}
	else
	{

		SprintSpeed = 550.0f;
		JumpVelocity = 550.0f;

	}
}

void AESCapistChar::Interact()
{
	FHitResult Hit;
	FVector Start = GetActorLocation();
	FVector End = Start + GetActorForwardVector() * 200.f;

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	DrawDebugLine(GetWorld(), Start, End, FColor::Green, false, 2.0f, 0, 2.0f);

	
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
			
			/*
			
			// 2. Ставим перед объектом (например, на 100 см назад от поверхности)
			FVector WorkbenchForward = HitActor->GetActorForwardVector();
			FVector TargetLocation = HitActor->GetActorLocation() - WorkbenchForward * 100.f;
			SetActorLocation(TargetLocation);

			// 3. Поворачиваемся лицом к верстаку
			FRotator LookAtRotation = (HitActor->GetActorLocation() - GetActorLocation()).Rotation();
			LookAtRotation.Pitch = 0.f; // чтобы не смотреть вверх/вниз
			LookAtRotation.Roll = 0.f;
			SetActorRotation(LookAtRotation);
			
			*/

		}
	}
}

void AESCapistChar::AimAssist()
{
	if (bAimAssist)
	{

		if (bisOptionalAttack)
		{
			CameraManager->GetCameraLocation();
			CameraManager->GetActorForwardVector();

			FVector TraceStart = CameraManager->GetActorForwardVector() * 100 + CameraManager->GetCameraLocation();
			FVector TraceEnd = CameraManager->GetActorForwardVector() * 10'000 + TraceStart;

			FHitResult HitResult;

			FCollisionQueryParams QueryParams;
			QueryParams.AddIgnoredActor(this);

			bool bHit = GetWorld()->SweepSingleByChannel(
				HitResult,
				TraceStart,
				TraceEnd,
				FQuat::Identity,
				ECC_Visibility,
				FCollisionShape::MakeSphere(40.0f),
				QueryParams);
			
			//Change on enemy c++ class in future
			if (HitResult.GetActor() && HitResult.GetActor()->GetClass()->IsChildOf(EnemyClassRef))
			{
				CameraManager->GetCameraLocation();
				FVector EnemyLocation = HitResult.GetActor()->GetActorLocation();
				EnemyLocation.Z = EnemyLocation.Z + 50.0f;

				FRotator TargetRotation = UKismetMathLibrary::FindLookAtRotation(CameraManager->GetCameraLocation(), EnemyLocation);

				FRotator NewRotation = FMath::RInterpTo(Controller->GetControlRotation(), TargetRotation, DeltaTimeVar, AimAssistStrength);
				Controller->SetControlRotation(NewRotation);
			}
		}
	}
}

bool AESCapistChar::WallRunningSystem(float TraceDrct, float LaunchDrct, float RightLeftVelocity, float LaunchVelocity)
{
	bCanWallRun = false;

	if (bIsInAir && !bInSafeZone)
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

				if (TraceDrct == 90.0f)
				{
					RightViewPoint = true;
				}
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

				FVector WallRunVelocity = GetActorForwardVector() * SprintSpeed;
				CharacterMovement->GravityScale = 0.3f;
				CharacterMovement->Velocity = FVector(WallRunVelocity.X, WallRunVelocity.Y, CharacterMovement->Velocity.Z);

				if (bIsJump )
				{
					//FVector LaunchMath = GetActorRightVector() * RightLeftVelocity * LaunchDrct + GetActorForwardVector();
					FVector LaunchMath = (CameraManager->GetActorForwardVector() * 700) + (GetActorRightVector() * LaunchDrct);
					FVector Launch = FVector(LaunchMath.X, LaunchMath.Y, LaunchVelocity);
					LaunchCharacter(Launch, true, true);
					
				
				}
			}
		}
		if (!bCanWallRun)
		{
			CharacterMovement->GravityScale = 1.0f;
			RightViewPoint = false;
			//DrawDebugLine(GetWorld(), Start, End, FColor::Green, false, 2.0f, 0, 2.0f);
		}

		return bCanWallRun;
	}

	return bCanWallRun;

}

FVector AESCapistChar::RoundVector(FVector VectorToRound, int NumberOfRound)
{
	if (NumberOfRound == 0)
	{
		
		return VectorToRound;
	}

	float X = FMath::RoundToFloat(VectorToRound.X / NumberOfRound) * NumberOfRound;
	float Y = FMath::RoundToFloat(VectorToRound.Y / NumberOfRound) * NumberOfRound;
	float Z = FMath::RoundToFloat(VectorToRound.Z / NumberOfRound) * NumberOfRound;

	return FVector(X, Y, Z);
}

void AESCapistChar::Cover(float Alpha)
{
	if (!bIsInAir)
	{

		FVector TraceStartTop = GetActorLocation() + FVector(0.0f, 0.0f, 100.0f);

		FVector TraceEndTop = CameraManager->GetActorForwardVector();
		TraceEndTop.Z = 0.0f;
		TraceEndTop = TraceEndTop * 300.0f;
		TraceEndTop = TraceStartTop + TraceEndTop;

		FHitResult HitResultTop;

		FCollisionQueryParams QueryParams;
		QueryParams.AddIgnoredActor(this);

		bool bHitTop = GetWorld()->LineTraceSingleByChannel(
			HitResultTop,
			TraceStartTop,
			TraceEndTop,
			ECC_Visibility,
			QueryParams
		);
		DrawDebugLine(GetWorld(), TraceStartTop, TraceEndTop, FColor::Green, false, 2.0f, 0, 2.0f);

		FHitResult HitResultDown;

		FVector TraceStartDown = GetActorLocation() - FVector(0.0f, 0.0f, 25.0f);

		FVector TraceEndDown = CameraManager->GetActorForwardVector();
		TraceEndDown.Z = 0.0f;
		TraceEndDown = TraceEndDown * 300.0f;
		TraceEndDown = TraceStartDown + TraceEndDown;

		bool bHitDown = GetWorld()->LineTraceSingleByChannel(
			HitResultDown,
			TraceStartDown,
			TraceEndDown,
			ECC_Visibility,
			QueryParams
		);
	 
		DrawDebugLine(GetWorld(), TraceStartDown, TraceEndDown, FColor::Green, false, 2.0f, 0, 2.0f);

		float DistanceTop = FMath::RoundToInt(HitResultTop.Distance / 50.f) * 50;
		float DistanceDown = FMath::RoundToInt(HitResultDown.Distance / 50.f) * 50;

		bCanCover = bHitTop && bHitDown && DistanceTop == DistanceDown && !bIsInAir;

		if (bCanCover)
		{
			FVector TargetLocation = HitResultTop.ImpactPoint - TraceEndTop;
			TargetLocation.Normalize();
			TargetLocation = TargetLocation * -40;
			TargetLocation = HitResultTop.ImpactPoint - TargetLocation;
			TargetLocation.Z = GetActorLocation().Z;
			FVector LocationToSet = FMath::Lerp(GetActorLocation(), TargetLocation, Alpha);

			SetActorLocation(LocationToSet);

			FRotator Rotation = FRotationMatrix::MakeFromX(HitResultTop.ImpactNormal).Rotator();
			FRotator RotationToSet = FMath::Lerp(GetActorRotation(), Rotation, Alpha);

			SetActorRotation(RotationToSet);

			if (SetActorRotation(RotationToSet))
			{

				bIsCovering = true;

			}
			else
			{
				bIsCovering = false;
			}
		}
	}
}

void AESCapistChar::CoveringSystem()
{
	if (bIsCovering)
	{
		CharacterMovement->bOrientRotationToMovement = false;
		CharacterMovement->bUseControllerDesiredRotation = false;


		FVector TraceStart = GetActorLocation() + FVector(0.0f, 0.0f, 25.0f);
		FVector TraceEnd = GetActorForwardVector() * -70.0f + TraceStart;

		FHitResult HitResult;
		FCollisionQueryParams QueryParams;
		QueryParams.AddIgnoredActor(this);

		bool bHit = GetWorld()->LineTraceSingleByChannel(
			HitResult,
			TraceStart,
			TraceEnd,
			ECC_Visibility,
			QueryParams
		);

		DrawDebugLine(GetWorld(), TraceStart, TraceEnd, FColor::Red, false, 2.0f, 0, 2.0f);


		

		FVector RoundedInputVector = RoundVector(CharacterMovement->GetLastInputVector() * 70.0f + (GetActorLocation() + FVector(0.0f, 0.0f, 50.0f)), 10);
		FVector RoundedForwardVector = RoundVector((GetActorLocation() + FVector(0.0f, 0.0f, 75.0f)) + (GetActorForwardVector() * 70.0f), 10);

		RoundedInputVector.Z = 0.0f;
		RoundedForwardVector.Z = 0.0f;


		RightCoverWallPick = CoveringWallForPick(70.0f);
		LeftCoverWallPick = CoveringWallForPick(-70.0f);

		bool bUnCover = RoundedInputVector == RoundedForwardVector || !bHit;

			if (bUnCover)
			{
				bIsCovering = false;
				bCanPickRightWall = false;
				bCanPickLeftWall = false;
				CharacterMovement->SetMovementMode(MOVE_Walking);
			}
			if (!bUnCover)
			{

				CharacterMovement->SetPlaneConstraintEnabled(true);
				CharacterMovement->SetPlaneConstraintNormal(HitResult.ImpactNormal);

			}
	}
	if (!bIsCovering)
	{

		CharacterMovement->bOrientRotationToMovement = true;
		CharacterMovement->SetPlaneConstraintEnabled(false);

	}
}

FVector AESCapistChar::CoveringWallForPick(float Position)
{

	FVector TraceStartVector = GetActorLocation() + FVector(0.0f, 0.0f, 50.0f) + (GetActorRightVector() * Position);
	FVector TraceEndVector = GetActorForwardVector() * -70.0f + TraceStartVector;

	FHitResult HitResult;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);

	bool bHit = GetWorld()->LineTraceSingleByChannel(
		HitResult,
		TraceStartVector,
		TraceEndVector,
		ECC_Visibility,
		QueryParams
	);

	DrawDebugLine(GetWorld(), TraceStartVector, TraceEndVector, FColor::Green, false, 2.0f, 0, 2.0f);


	FVector RoundedStart = RoundVector(TraceStartVector, 50);
	FVector RoundedInput = RoundVector(CharacterMovement->GetLastInputVector() * 70.f + (GetActorLocation() + FVector(0.0f, 0.0f, 50.0f)), 50);


	UE_LOG(LogTemp, Warning, TEXT("RoundedStart: %s"), *RoundedStart.ToString());
	UE_LOG(LogTemp, Error, TEXT("RoundedInput: %s"), *RoundedInput.ToString());


	bool bCanPick = !bHit && RoundedStart == RoundedInput && !bisOptionalAttack;

	if (bCanPick)
	{
		CharacterMovement->DisableMovement();
	}
	if (!bCanPick)
	{
		CharacterMovement->SetMovementMode(MOVE_Walking);
		
	}
		if (Position == 70.0f && !bHit)
		{
			bCanPickRightWall = true;
			bCanPickLeftWall = false;
			RightViewPoint = true;
		}
		if (Position == -70.0f && !bHit)
		{
			bCanPickRightWall = false;
			bCanPickLeftWall = true;
			RightViewPoint = false;
		}

	return TraceStartVector;

}



//попа няшка крамбл куки тинкий  