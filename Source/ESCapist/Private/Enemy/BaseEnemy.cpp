// Fill out your copyright notice in the Description page of Project Settings.

#include "Enemy/BaseEnemy.h"


// Sets default values
ABaseEnemy::ABaseEnemy()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

    //Variables
    HitPoints = 100.0f;


	PhysicalAnimation = CreateDefaultSubobject<UPhysicalAnimationComponent>(TEXT("PhysicalAnimation"));
	PhysicalAnimation->SetSkeletalMeshComponent(GetMesh());

    
    PhysAnimSettings.OrientationStrength = 1000.0f;  // Сила ориентации
    PhysAnimSettings.AngularVelocityStrength = 100.0f;  // Сила угловой скорости
    PhysAnimSettings.PositionStrength = 300.0f;  // Сила позиционирования
    PhysAnimSettings.VelocityStrength = 100.0f;  // Сила скорости
    PhysAnimSettings.bIsLocalSimulation = false;
}

void ABaseEnemy::BeginPlay()
{
	Super::BeginPlay();

	OnTakePointDamage.AddDynamic(this, &ABaseEnemy::OnMyPointDamage);
}
void ABaseEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ABaseEnemy::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);


}


void ABaseEnemy::Attack()
{
}

void ABaseEnemy::DealDamage()
{
}

void ABaseEnemy::OnMyPointDamage(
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
    UE_LOG(LogTemp, Warning, TEXT("BoneIndex for '%s'"), *BoneName.ToString());
    if (BoneName == FName("head"))
    {
        HitPoints = HitPoints - Damage * 100.0f;
        UE_LOG(LogTemp, Warning, TEXT("IN HEAD! %f"), Damage);
    }
    else
    {
        HitPoints = HitPoints - Damage;
    }

    if (HitPoints <= 15.0f)
    {
        PhysicalAnimation->ApplyPhysicalAnimationSettings(BoneName, PhysAnimSettings);
        PhysicalAnimation->SetStrengthMultiplyer(0.1);

        GetMesh()->SetAllBodiesBelowSimulatePhysics(BoneName, true);
        GetMesh()->AddImpulseAtLocation(((GetActorForwardVector() * -1.0f) * HitLocation) * 20.0f, HitLocation, BoneName);
        
    }
    if (HitPoints <= 0.0f)
    {
        PhysicalAnimation->ApplyPhysicalAnimationSettings(FName("pelvis"), PhysAnimSettings);
        GetMesh()->SetSimulatePhysics(true);
    }

}




