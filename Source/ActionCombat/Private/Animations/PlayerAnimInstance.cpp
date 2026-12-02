// Fill out your copyright notice in the Description page of Project Settings.


#include "Animations/PlayerAnimInstance.h"

void UPlayerAnimInstance::UpdateSpeed()
{
	APawn* PawnRef{ TryGetPawnOwner()};
	if (!IsValid(PawnRef)) { return; }
	FVector Velocity{ PawnRef->GetVelocity() };
	CurrentSpeed = Velocity.Length();
}

void UPlayerAnimInstance::UpdateDirection()
{
	APawn* PawnRef{ TryGetPawnOwner() };
	if (!IsValid(PawnRef)||!bIsInLockon) { return; }
	CurrentDirection = CalculateDirection(
		PawnRef->GetVelocity(),
		PawnRef->GetActorRotation()
	);
}

void UPlayerAnimInstance::HandleUpdatedTarget(AActor* NewTargetRef)
{
	bIsInLockon = IsValid(NewTargetRef);
}
