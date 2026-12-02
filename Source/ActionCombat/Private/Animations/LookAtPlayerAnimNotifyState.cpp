// Fill out your copyright notice in the Description page of Project Settings.


#include "Animations/LookAtPlayerAnimNotifyState.h"
#include "Character/LookAtPlayerComponent.h"

void ULookAtPlayerAnimNotifyState::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	ULookAtPlayerComponent* LookAtPlayerComp{ MeshComp->GetOwner()
		->FindComponentByClass<ULookAtPlayerComponent>() };
	if (LookAtPlayerComp)
	{
		LookAtPlayerComp->bCanRotate = true;
	}
}

void ULookAtPlayerAnimNotifyState::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	ULookAtPlayerComponent* LookAtPlayerComp{ MeshComp->GetOwner()
		->FindComponentByClass<ULookAtPlayerComponent>() };
	if (LookAtPlayerComp)
	{
		LookAtPlayerComp->bCanRotate = false;
	}
}
