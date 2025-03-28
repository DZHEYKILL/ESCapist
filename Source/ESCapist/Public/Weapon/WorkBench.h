// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Character/Interactable.h" 

#include "WorkBench.generated.h"



UCLASS()
class ESCAPIST_API AWorkBench : public AActor , public IInteractable
{

	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWorkBench();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	//UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Interaction")
	virtual void Interact_Implementation(APawn* InstigatorPawn) override;
};
