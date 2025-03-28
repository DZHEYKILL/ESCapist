// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WeaponComponent.generated.h"

UCLASS()
class ESCAPIST_API AWeaponComponent : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWeaponComponent();

	UPROPERTY(VisibleAnywhere, Category = "Components")
	USceneComponent* RootScene;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "WeaponComponent")
	UStaticMeshComponent* StaticMesh;

};
