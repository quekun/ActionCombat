// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "EStat.h"
#include "Combat/CombatComponent.h"
#include "BossStatsComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnBossHealthChangedSignature, float, NewHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnBossZeroHealthSignature);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ACTIONCOMBAT_API UBossStatsComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UBossStatsComponent();

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TMap<EBossStat_2, float> BossStats;

protected:
	virtual void BeginPlay() override;

public:	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable)
	void ReduceHealth(float Damage);

	UPROPERTY(BlueprintAssignable)
	FOnBossHealthChangedSignature OnHealthChangedDelegate;

	UPROPERTY(BlueprintAssignable)
	FOnBossZeroHealthSignature OnZeroHealthDelegate;

};
