// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/AI/BTS_PlayerDistance.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
void UBTS_PlayerDistance::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	FVector PlayerLocation{GetWorld()->GetFirstPlayerController()->
		GetPawn()->GetActorLocation()};

	FVector CurrentLocation{ OwnerComp.GetAIOwner()->
		GetPawn()->GetActorLocation() };

	float Distance{ 
		static_cast<float>(FVector::Distance(PlayerLocation, CurrentLocation)) 
	};
	OwnerComp.GetBlackboardComponent()->SetValueAsFloat(
		TEXT("Distance"),
		Distance
	);
}
