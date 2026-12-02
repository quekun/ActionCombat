// Fill out your copyright notice in the Description page of Project Settings.


#include "Combat/BlockComponent.h"
#include "GameFramework/Character.h"
#include "Interface/MainPlayer.h"

// Sets default values for this component's properties
UBlockComponent::UBlockComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UBlockComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
}


// Called every frame
void UBlockComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

bool UBlockComponent::Check(AActor* Attacker)
{
	
	ACharacter* CharacterRef{ Cast<ACharacter>(GetOwner()) };
	if (!CharacterRef->Implements<UMainPlayer>()) { return true; }

	IMainPlayer* MainPlayerRef{ Cast<IMainPlayer>(CharacterRef) };
	if (!MainPlayerRef) { return true; }
	if (!MainPlayerRef->HasEnoughStamina(BlockStanimaCost)) { return true; }

	FVector AttackerForward{ Attacker->GetActorForwardVector() };
	FVector PlayerForward{ CharacterRef->GetActorForwardVector()};
	double Result{ FVector::DotProduct(AttackerForward, PlayerForward) };

	if (Result >= 0) { return true; }

	CharacterRef->PlayAnimMontage(BlockAnimMontage);
	OnBlockPerformedDelegate.Broadcast(BlockStanimaCost);
	return false;
}