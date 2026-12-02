// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/AI/BTT_ChargeAttack.h"
#include "GameFramework/Character.h"
#include "AIController.h"
#include "Kismet/KismetMathLibrary.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Character/EStat.h"
#include "Animations/BossAnimInstance.h"
#include "Navigation/PathFollowingComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
UBTT_ChargeAttack::UBTT_ChargeAttack()
{

	bNotifyTick = true;
	MoveCompletedDelegate.BindUFunction(this, FName("HandleMoveCompleted"));
}

EBTNodeResult::Type UBTT_ChargeAttack::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	int32 State{ OwnerComp.GetBlackboardComponent()->GetValueAsEnum(TEXT("CurrentState")) };
	UE_LOG(LogTemp, Warning, TEXT("Charge"));
	UE_LOG(LogTemp, Warning, TEXT("State: %d"), State);
	AIControllerRef =OwnerComp.GetAIOwner() ;
	if (!AIControllerRef) { return EBTNodeResult::Failed; }

	CharacterRef= AIControllerRef->GetCharacter() ;
	if (!IsValid(CharacterRef)) { return EBTNodeResult::Failed; }
	
	BossAnimInstanceRef= Cast<UBossAnimInstance>(CharacterRef->GetMesh()->GetAnimInstance());
	if (!IsValid(BossAnimInstanceRef)) { return EBTNodeResult::Failed; }

	bIsFinished = false;

	OwnerComp.GetBlackboardComponent()->SetValueAsBool(
		TEXT("IsReadyToCharge"),
		false
	);

	BossAnimInstanceRef->bIsCharging = true;

	return EBTNodeResult::InProgress;
}



void UBTT_ChargeAttack::TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	bool IsReadyToCharge{ OwnerComp.GetBlackboardComponent()
		->GetValueAsBool(TEXT("IsReadyToCharge")) };
	
	if (IsReadyToCharge)
	{
		OwnerComp.GetBlackboardComponent()->SetValueAsBool(
			TEXT("IsReadyToCharge"),
			false
		);
		ChargeAtPlayer();
	}
	//蓄力行为未完成的话，不会移除MoveCompletedDelegate，也不会返回成功状态
	if (!bIsFinished) { return; }

	UE_LOG(LogTemp, Warning, TEXT("Charge To Melee"));
	OwnerComp.GetBlackboardComponent()->SetValueAsEnum(
		TEXT("CurrentState"),
		static_cast<uint8>(EBossStat_1::Melee)
	);

	AIControllerRef->ReceiveMoveCompleted.Remove(MoveCompletedDelegate);

	FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
}

void UBTT_ChargeAttack::ChargeAtPlayer()
{
	
	APawn* PlayerPawn{ GetWorld()->GetFirstPlayerController()->GetPawn() };

	FVector PlayerLocation{ PlayerPawn->GetActorLocation() };
	FAIMoveRequest MoveRequest{ PlayerLocation };

	MoveRequest.SetUsePathfinding(true);
	MoveRequest.SetAcceptanceRadius(AcceptanceRadius);
	
	AIControllerRef->MoveTo(MoveRequest);
	AIControllerRef->SetFocus(PlayerPawn);

	AIControllerRef->ReceiveMoveCompleted.AddUnique(MoveCompletedDelegate);

	OriginalWalkSpeed = CharacterRef->GetCharacterMovement()->MaxWalkSpeed;
	CharacterRef->GetCharacterMovement()->MaxWalkSpeed = ChargeWalkSpeed;

}

void UBTT_ChargeAttack::HandleMoveCompleted()
{
	BossAnimInstanceRef->bIsCharging = false;
	
	FTimerHandle AttackTimer;
	CharacterRef->GetWorldTimerManager().SetTimer(
		AttackTimer,
		this, 
		&UBTT_ChargeAttack::AttackTimerTimeout,
		1.0f,
		false
	);

	CharacterRef->GetCharacterMovement()->MaxWalkSpeed = OriginalWalkSpeed;
}

void UBTT_ChargeAttack::AttackTimerTimeout()
{
	bIsFinished = true;
}
