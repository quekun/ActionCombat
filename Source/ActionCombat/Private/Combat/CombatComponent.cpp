// Fill out your copyright notice in the Description page of Project Settings.


#include "Combat/CombatComponent.h"
#include "GameFramework/Character.h"
#include "Interface/MainPlayer.h"
// Sets default values for this component's properties
UCombatComponent::UCombatComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UCombatComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	Characteref = Cast<ACharacter>(GetOwner());
}


// Called every frame
void UCombatComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UCombatComponent::ComboAttack()
{
	if (!Characteref) { return; }
	UE_LOG(LogTemp, Warning, TEXT("%d"), bCanAttack);
	if (!bCanAttack) { return; }

	if (GetOwner()->Implements<UMainPlayer>())
	{
		IMainPlayer* MainPlayerRef{ Cast<IMainPlayer>(Characteref) };
		//ÌåÁ¦²»¹»
		if (MainPlayerRef && !MainPlayerRef->HasEnoughStamina(AttackStanimaCost)) 
		{  
			return;
		}
	}

	bCanAttack = false;
	Characteref->PlayAnimMontage(AttackAnimtaions[ComboCount++]);
	if (ComboCount == AttackAnimtaions.Num()) {
		ComboCount = 0;
	}
	OnAttackPerformedDelegate.Broadcast(AttackStanimaCost);
}

void UCombatComponent::HandleRestartAttack()
{
	bCanAttack = true;
}

void UCombatComponent::RandomAttack()
{
	int32 RandomIndex{ FMath::RandRange(0, AttackAnimtaions.Num() - 1) };
	AnimDuration=Characteref->PlayAnimMontage(AttackAnimtaions[RandomIndex]);
}

