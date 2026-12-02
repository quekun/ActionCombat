// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/AI/BTT_MeleeAttack.h"
#include "GameFramework/Character.h"
#include "AIController.h"
#include "Kismet/KismetMathLibrary.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Character/EStat.h"
#include "Interface/Fighter.h"
#include "Navigation/PathFollowingComponent.h"
UBTT_MeleeAttack::UBTT_MeleeAttack()
{
	MoveDelegate.BindUFunction(this, TEXT("FinishMeleeAttack"));
	bNotifyTick = true;
}

EBTNodeResult::Type UBTT_MeleeAttack::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	bIsFinished = false;
	float Distance{OwnerComp.GetBlackboardComponent()->GetValueAsFloat(
		TEXT("Distance")
	)};
	int32 State{ OwnerComp.GetBlackboardComponent()->GetValueAsEnum(TEXT("CurrentState")) };
	UE_LOG(LogTemp, Warning, TEXT("Melee"));
	UE_LOG(LogTemp, Warning, TEXT("State: %d"), State);

	AAIController* AIRef{ OwnerComp.GetAIOwner()};

	if (Distance > AttackRadius)
	{
		APawn* PlayerPawn{ GetWorld()->GetFirstPlayerController()->GetPawn() };

		FAIMoveRequest MoveRequest(PlayerPawn);

		MoveRequest.SetUsePathfinding(true);
		MoveRequest.SetAcceptanceRadius(AcceptanceRadius);
		AIRef->SetFocus(PlayerPawn);

		AIRef->MoveTo(MoveRequest);
		AIRef->ReceiveMoveCompleted.AddUnique(MoveDelegate);
	}
	else
	{
		IFighter* FighterRef{ Cast<IFighter>(AIRef->GetCharacter()) };
		if(FighterRef)
		{
			FighterRef->MeleeAttack();
		}
		FTimerHandle MeleeAttackTimerHandle;

		GetWorld()->GetTimerManager().SetTimer(
			MeleeAttackTimerHandle,
			this,
			&UBTT_MeleeAttack::FinishMeleeAttack,
			FighterRef->GetAnimDuration(),
			false
		);
		UE_LOG(LogTemp, Warning, TEXT("StartTimer"));
	}
	return EBTNodeResult::InProgress;
}

void UBTT_MeleeAttack::FinishMeleeAttack()
{
	UE_LOG(LogTemp, Warning, TEXT("EndTimer"));
	bIsFinished = true;
}

void UBTT_MeleeAttack::TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	float Distance{ OwnerComp.GetBlackboardComponent()->GetValueAsFloat(
		TEXT("Distance")
	) };
	AAIController* AIRef{ OwnerComp.GetAIOwner() };
	IFighter* FighterRef{ Cast<IFighter>(AIRef->GetCharacter()) };
	if(Distance>FighterRef->GetMeleeRange())
	{
		UE_LOG(LogTemp, Warning, TEXT("Melee To Range"));
		OwnerComp.GetBlackboardComponent()->SetValueAsEnum(
			TEXT("CurrentState"),
			static_cast<uint8>(EBossStat_1::Range)
		);
		AbortTask(OwnerComp, NodeMemory);
		FinishLatentTask(OwnerComp, EBTNodeResult::Aborted);
		
		AIRef->StopMovement();
		AIRef->ClearFocus(EAIFocusPriority::Gameplay);
		AIRef->ReceiveMoveCompleted.Remove(MoveDelegate);
	}
	UE_LOG(LogTemp, Warning, TEXT("%d"), bIsFinished);
	if(bIsFinished)
	{
		UE_LOG(LogTemp, Warning, TEXT("MeleeSuccess"));
		FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
		AIRef->ReceiveMoveCompleted.Remove(MoveDelegate);
	}
	
}
