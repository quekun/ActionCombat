// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "EStat.h"
#include "Combat/CombatComponent.h"

#include "PlayerStatsComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayerHealthChangedSignature, float, NewHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayerStaminaChangedSignature, float, NewStamina);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPlayerZeroHealthSignature);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ACTIONCOMBAT_API UPlayerStatsComponent : public UActorComponent
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	double StanimaRegenRate{ 10.f };

	UPROPERTY(VisibleAnywhere)
	bool bCanRegen{ true };

	UPROPERTY(EditAnywhere)
	float RegenDelayDuration{ 2.f };

public:	
	// Sets default values for this component's properties
	UPlayerStatsComponent();

	UPROPERTY(BlueprintReadWrite,EditAnywhere)
	TMap<EPlayerStat, float> PlayerStats;


protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	
public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable)
	void ReduceHealth(float Damage, AActor* Attacker);

	UFUNCTION(BlueprintCallable)
	void ReduceStamina(float AttackStaminaCost);

	UFUNCTION(BlueprintCallable)
	void RegenStamina();

	UFUNCTION()
	void EnableRegen();

	UFUNCTION(BlueprintPure)
	float GetStatPercentage(EPlayerStat Current,EPlayerStat Max);

	UPROPERTY(BlueprintAssignable)
	FOnPlayerHealthChangedSignature OnHealthChangedDelegate;

	UPROPERTY(BlueprintAssignable)
	FOnPlayerStaminaChangedSignature OnStaminaChangedDelegate;

	UPROPERTY(BlueprintAssignable)
	FOnPlayerZeroHealthSignature OnZeroHealthDelegate;
};
