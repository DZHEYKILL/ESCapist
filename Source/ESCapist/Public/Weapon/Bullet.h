// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Bullet.generated.h"

class UProjectileMovementComponent;

UCLASS()
class ESCAPIST_API ABullet : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABullet();
public:

	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly)
	UStaticMeshComponent* BulletMesh;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite ,Category = "Movement")
	UProjectileMovementComponent* ProjectileMovement;
};
