// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTT_ChargeAttack.generated.h"

/**
 * 
 */
UCLASS()
class ACTIONCOMBAT_API UBTT_ChargeAttack : public UBTTaskNode
{
	GENERATED_BODY()
	

	UPROPERTY(EditAnywhere)
	double Threshold{ 0.9 };

	UPROPERTY(EditAnywhere)
	float AcceptanceRadius{ 100.f };

	TObjectPtr<AAIController>AIControllerRef{ nullptr };
	TObjectPtr<ACharacter>CharacterRef{ nullptr };
	TObjectPtr<class UBossAnimInstance>BossAnimInstanceRef{ nullptr };

	FScriptDelegate MoveCompletedDelegate;

	UPROPERTY(EditAnywhere)
	float ChargeWalkSpeed{ 2000.f };

	bool bIsFinished{ false };
public:
	UBTT_ChargeAttack();

	virtual EBTNodeResult::Type ExecuteTask(
		UBehaviorTreeComponent& OwnerComp,
		uint8* NodeMemory
	) override;

	void ChargeAtPlayer();

	UFUNCTION()
	void HandleMoveCompleted();

	UFUNCTION()
	void AttackTimerTimeout();

	float OriginalWalkSpeed;
protected:
	virtual void TickTask(
		UBehaviorTreeComponent& OwnerComp,
		uint8* NodeMemory,
		float DeltaSeconds
	) override;
};
