// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon/WorkBench.h"
#include "Character/ESCapistChar.h"
#include "Weapon/BaseWeapon.h"
#include "Weapon/WeaponComponent/WeaponComponent.h"
#include "Camera/CameraComponent.h"

// Sets default values
AWorkBench::AWorkBench()
{

	Scene = CreateDefaultSubobject<USceneComponent>("SceneComponent");
	RootComponent = Scene;
	
}


void AWorkBench::BeginPlay()
{
	Super::BeginPlay();



	//ACharacter* ESCapistChar = Cast<ACharacter>(GetWorld()->GetFirstPlayerController()->GetPawn());

}
void AWorkBench::Interact_Implementation(APawn* InstigatorPawn)
{
	/*
	
		if (InstigatorPawn)
		{

				ESCapistChar = Cast<AESCapistChar>(InstigatorPawn);

				if (ESCapistChar)
				{

					ActorMainWeapon = ESCapistChar->ActorMainWeapon;

					UE_LOG(LogTemp, Warning, TEXT("Work Bench SU4KA! %s"), *InstigatorPawn->GetName());
				}
				return;
			
		}
	
	*/
}
void AWorkBench::SetWeapon(TSubclassOf<ABaseWeapon> WeaponToSet)
{



}
void AWorkBench::SetComponent(FString ComponentNameToSet, TSubclassOf<AWeaponComponent> ComponentToSet)
{
	
	if (ESCapistChar)
	{
		ActorMainWeapon = ESCapistChar->ActorMainWeapon;

	}

	if (ActorMainWeapon)
	{
		UE_LOG(LogTemp, Warning, TEXT("Actor %s has begun play!"), *ActorMainWeapon->GetName());

		if (ActorMainWeapon->Components.FindRef(ComponentNameToSet))
		{
			ActorMainWeapon->Components.FindRef(ComponentNameToSet)->Destroy();

			AWeaponComponent* NewComponent = GetWorld()->SpawnActor<AWeaponComponent>(
				ComponentToSet,
				ESCapistChar->GetActorLocation(),
				ESCapistChar->GetActorRotation()); 

			if (NewComponent)
			{
				ActorMainWeapon->Components.Add(ComponentNameToSet,NewComponent);

				ActorMainWeapon->Components.FindRef(ComponentNameToSet)->AttachToComponent(ActorMainWeapon->WeaponMesh,
					FAttachmentTransformRules(
						EAttachmentRule::SnapToTarget, 
						EAttachmentRule::SnapToTarget, 
						EAttachmentRule::KeepRelative, 
						true), 
						NewComponent->SocketName);
				
				
				if (ComponentNameToSet == "Butt")
				{
					ActorMainWeapon->ComponentsRefArray[0] = ComponentToSet;
				}
				else if (ComponentNameToSet == "Barrel")
				{
					ActorMainWeapon->ComponentsRefArray[1] = ComponentToSet;
				}
				else if (ComponentNameToSet == "Clip")
				{
					ActorMainWeapon->ComponentsRefArray[2] = ComponentToSet;
				}
				else if (ComponentNameToSet == "Grip")
				{
					ActorMainWeapon->ComponentsRefArray[3] = ComponentToSet;
				}

				ActorMainWeapon->UpdateAttributes();
			}
	}

	}
	

}
AWeaponComponent* AWorkBench::GetComponent(FString ComponentNameToGet)
{

	if (ESCapistChar)
	{
		ActorMainWeapon = ESCapistChar->ActorMainWeapon;

	}

	if (ActorMainWeapon)
	{
		UE_LOG(LogTemp, Warning, TEXT("Actor %s has begun play!"), *ActorMainWeapon->GetName());

		if (ActorMainWeapon->Components.FindRef(ComponentNameToGet))
		{
			AWeaponComponent* ComponentToGet = ActorMainWeapon->Components.FindRef(ComponentNameToGet);
			if (ComponentToGet)
			{
				return ComponentToGet;

			}

		}
	}
	return nullptr;
}
