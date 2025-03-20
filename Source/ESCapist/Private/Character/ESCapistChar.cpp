// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/ESCapistChar.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"


// Sets default values
AESCapistChar::AESCapistChar()
{
	//Variavles
	WalkSpeed = 180.0f;
	SprintSpeed = 540.0f;

	//Components
	SpringArm = CreateDefaultSubobject<USpringArmComponent>("SpringArm");
	SpringArm->SetupAttachment(GetMesh(),TEXT("CameraSocket"));
	SpringArm->bUsePawnControlRotation = true;
	bUseControllerRotationYaw = false;

	Camera = CreateDefaultSubobject<UCameraComponent>("Camera");
	Camera->SetupAttachment(SpringArm);

	CharacterMovement = GetCharacterMovement();
	CharacterMovement->bOrientRotationToMovement = true;
	CharacterMovement->MaxWalkSpeed = WalkSpeed;
	CharacterMovement->MaxAcceleration = 500.0f;
	CharacterMovement->BrakingDecelerationWalking = 800.0f;
	CharacterMovement->BrakingFriction = 0.4f;
	CharacterMovement->JumpZVelocity = 560.0f;
	CharacterMovement->AirControlBoostMultiplayer = 0.1f;
}

// Called when the game starts or when spawned
void AESCapistChar::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AESCapistChar::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	bIsInAir = CharacterMovement->IsFalling();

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

	PlayerInputComponent->BindAction("Sprint", IE_Pressed, this, &AESCapistChar::SprintStart);
	PlayerInputComponent->BindAction("Sprint", IE_Released, this, &AESCapistChar::SprintStop);

}

void AESCapistChar::MoveForward(float AxisValue)
{
	if (AxisValue != 0.0f) {

	FRotator ControlRotation = Controller->GetControlRotation();
	FVector ForwardVector = FRotationMatrix(ControlRotation).GetUnitAxis(EAxis::X);
	ForwardVector.Z = 0.0f;
	ForwardVector.Normalize();

	AddMovementInput(ForwardVector, AxisValue);
	}
}

void AESCapistChar::MoveRight(float AxisValue)
{
	if (AxisValue != 0.0f)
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
}

void AESCapistChar::Turn(float AxisValue)
{
	AddControllerPitchInput(AxisValue);
}

void AESCapistChar::JumpStart()
{
	Jump();
}

void AESCapistChar::JumpStop()
{
	StopJumping();
	
}

void AESCapistChar::SprintStart()
{
	CharacterMovement->MaxWalkSpeed = SprintSpeed;
	bisSprint = true;
}

void AESCapistChar::SprintStop()
{
	CharacterMovement->MaxWalkSpeed = WalkSpeed;
	bisSprint = false;
}

