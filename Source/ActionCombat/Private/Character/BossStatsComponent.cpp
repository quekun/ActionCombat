// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/BossStatsComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
// Sets default values for this component's properties
UBossStatsComponent::UBossStatsComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UBossStatsComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
}


// Called every frame
void UBossStatsComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}


void UBossStatsComponent::ReduceHealth(float Damage)
{
	if (BossStats[EBossStat_2::Health] <= 0) { return; }

	BossStats[EBossStat_2::Health] -= Damage;
	BossStats[EBossStat_2::Health] = UKismetMathLibrary::Clamp(
		BossStats[EBossStat_2::Health],
		0,
		BossStats[EBossStat_2::MaxHealth]
	);
	OnHealthChangedDelegate.Broadcast(BossStats[EBossStat_2::Health] / BossStats[EBossStat_2::MaxHealth]);
	if(BossStats[EBossStat_2::Health] == 0)
	{
		OnZeroHealthDelegate.Broadcast();
	}
}

