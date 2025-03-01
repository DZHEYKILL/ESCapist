// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/ESCapistChar.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

// Sets default values
AESCapistChar::AESCapistChar()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	SpringArm = CreateDefaultSubobject<USpringArmComponent>("SpringArm");
	SpringArm->SetupAttachment(RootComponent);
	SpringArm->bUsePawnControlRotation = true;
	bUseControllerRotationYaw = false;

	Camera = CreateDefaultSubobject<UCameraComponent>("Camera");
	Camera->SetupAttachment(SpringArm);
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

}

// Called to bind functionality to input
void AESCapistChar::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	PlayerInputComponent->BindAxis("MoveForward", this, &AESCapistChar::MoveForward);
	PlayerInputComponent->BindAxis("MoveRight", this, &AESCapistChar::MoveRight);

	PlayerInputComponent->BindAxis("LookUp", this, &AESCapistChar::LookUp);
	PlayerInputComponent->BindAxis("Turn", this, &AESCapistChar::Turn);

	//PlayerInputComponent->BindAction("Jump", IE_Pressed, this, &AESCapistChar::fJump);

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
	AddControllerPitchInput(AxisValue);
}

void AESCapistChar::Turn(float AxisValue)
{
	AddControllerYawInput(AxisValue);
}

