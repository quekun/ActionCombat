// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/PlayerStatsComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Interface/Fighter.h"
	



// Sets default values for this component's properties
UPlayerStatsComponent::UPlayerStatsComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
	
}


// Called when the game starts
void UPlayerStatsComponent::BeginPlay()
{
	Super::BeginPlay();	
}


// Called every frame
void UPlayerStatsComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
	
}

void UPlayerStatsComponent::ReduceHealth(float Damage,AActor* Attacker)
{
	IFighter* FighterRef{ Cast<IFighter>(GetOwner())};
	if (!FighterRef) { return; }
	if (!FighterRef->CanTakeDamage(Attacker)) { return; }

	if (PlayerStats[EPlayerStat::Health] <= 0) { return; }

	FighterRef->PlayHurtAnimation();
	
	PlayerStats[EPlayerStat::Health] -= Damage;
	PlayerStats[EPlayerStat::Health] = UKismetMathLibrary::Clamp(
		PlayerStats[EPlayerStat::Health],
		0,
		PlayerStats[EPlayerStat::MaxHealth]
	);
	OnHealthChangedDelegate.Broadcast(GetStatPercentage(EPlayerStat::Health, EPlayerStat::MaxHealth));
	if(PlayerStats[EPlayerStat::Health]==0)
	{
		OnZeroHealthDelegate.Broadcast();
	}
}

void UPlayerStatsComponent::ReduceStamina(float AttackStaminaCost)
{
	if (PlayerStats[EPlayerStat::Stamina] <= 0) { return; }
	PlayerStats[EPlayerStat::Stamina] -= AttackStaminaCost;
	PlayerStats[EPlayerStat::Stamina] = UKismetMathLibrary::Clamp(
		PlayerStats[EPlayerStat::Stamina],
		0,
		PlayerStats[EPlayerStat::MaxStamina]
	);
	bCanRegen = false;
	UKismetSystemLibrary::RetriggerableDelay(
		this,
		RegenDelayDuration,
		FLatentActionInfo{ 0, 100, TEXT("EnableRegen"), this }
	);
	OnStaminaChangedDelegate.Broadcast(GetStatPercentage(EPlayerStat::Stamina, EPlayerStat::MaxStamina));
}

void UPlayerStatsComponent::RegenStamina()
{
	if (!bCanRegen) { return; }
	PlayerStats[EPlayerStat::Stamina]=UKismetMathLibrary::FInterpTo_Constant(
		PlayerStats[EPlayerStat::Stamina],
		PlayerStats[EPlayerStat::MaxStamina],
		GetWorld()->DeltaTimeSeconds,
		StanimaRegenRate
	);
	OnStaminaChangedDelegate.Broadcast(GetStatPercentage(EPlayerStat::Stamina, EPlayerStat::MaxStamina));
}

void UPlayerStatsComponent::EnableRegen()
{
	bCanRegen = true;
}

float UPlayerStatsComponent::GetStatPercentage(EPlayerStat Current, EPlayerStat Max)
{
	return PlayerStats[Current] / PlayerStats[Max];
}

