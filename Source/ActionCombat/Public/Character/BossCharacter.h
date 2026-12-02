// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Interface/Enemy.h"
#include "EStat.h"
#include "Interface/Fighter.h"



#include "BossCharacter.generated.h"

UCLASS()
class ACTIONCOMBAT_API ABossCharacter : public ACharacter,public  IEnemy, public IFighter
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	EBossStat_1 InitialState;

	TObjectPtr<class UBlackboardComponent> BlackboardComp;

public:
	// Sets default values for this character's properties
	ABossCharacter();


	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TObjectPtr<class UBossStatsComponent> BossStatsComp;

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TObjectPtr<class UCombatComponent> CombatComp;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere)
	TObjectPtr<UAnimMontage> DeathAnimationMontage;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UFUNCTION(BlueprintCallable)
	void DetectPawn(APawn* PawnDetected, APawn* PawnToDetect);

	virtual float GetDamage() override;

	virtual void MeleeAttack() override;

	virtual float GetAnimDuration() override;

	virtual float GetMeleeRange() override;

	UFUNCTION()
	void HandlePlayerDeath();
	
	UFUNCTION(BlueprintCallable)
	void HandleDeath();

	void FinishDeathAnim();

	virtual bool CanTakeDamage(AActor* Attacker) override;
};
