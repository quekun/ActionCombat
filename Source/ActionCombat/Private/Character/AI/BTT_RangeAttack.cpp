// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/AI/BTT_RangeAttack.h"
#include "GameFramework/Character.h"
#include "AIController.h"
#include "Kismet/KismetMathLibrary.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Character/EStat.h"
#include "Interface/Fighter.h"

EBTNodeResult::Type UBTT_RangeAttack::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	int32 State{ OwnerComp.GetBlackboardComponent()->GetValueAsEnum(TEXT("CurrentState")) };
	UE_LOG(LogTemp, Warning, TEXT("Range"));
	UE_LOG(LogTemp, Warning, TEXT("State: %d"),State);
	ACharacter* CharacterRef{ OwnerComp.GetAIOwner()->GetCharacter() };
	if (!IsValid(CharacterRef)) { return EBTNodeResult::Failed; }
	
	float DistanceToPlayer{ OwnerComp.GetBlackboardComponent()->GetValueAsFloat(TEXT("Distance")) };

	IFighter* FighterRef{ Cast<IFighter>(CharacterRef) };

	if(DistanceToPlayer < FighterRef->GetMeleeRange())
	{
		OwnerComp.GetBlackboardComponent()->SetValueAsEnum(
			TEXT("CurrentState"),
			static_cast<uint8>(EBossStat_1::Melee)
		);
		AbortTask(OwnerComp, NodeMemory);
		UE_LOG(LogTemp, Warning, TEXT("Range To Melee"));
		return EBTNodeResult::Aborted;
	}

	double RandomValue{ UKismetMathLibrary::RandomFloatInRange(0, 1) };
	if (RandomValue > Threshold)
	{
		Threshold = 0.9;
		OwnerComp.GetBlackboardComponent()->SetValueAsEnum(
			TEXT("CurrentState"),
			static_cast<uint8>(EBossStat_1::Charge)
		);
	}
	else
	{
		Threshold -= 0.1;
	}
	CharacterRef->PlayAnimMontage(RangeAttack);
	return EBTNodeResult::Succeeded;
}
