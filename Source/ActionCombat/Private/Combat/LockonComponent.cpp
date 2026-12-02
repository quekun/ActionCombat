// Fill out your copyright notice in the Description page of Project Settings.


#include "Combat/LockonComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "GameFramework/SpringArmComponent.h"
#include "Interface/Enemy.h"
// Sets default values for this component's properties
ULockonComponent::ULockonComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void ULockonComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	OwnerRef = GetOwner<ACharacter>();
	Controller = GetWorld()->GetFirstPlayerController();
	MovementComp = OwnerRef->GetCharacterMovement();
	SpringArmComp = OwnerRef->FindComponentByClass<USpringArmComponent>();
}





// Called every frame
void ULockonComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
	if (!IsValid(CurrentTargetActor)) { return; }
	FVector CurrentLocation{ OwnerRef->GetActorLocation() };
	FVector TargetLocation{ CurrentTargetActor->GetActorLocation() };
	
	//视角向下倾斜
	TargetLocation.Z -= 100.f;

	double distance{ FVector::Distance(CurrentLocation,TargetLocation) };
	if (distance >= BreakDistance)
	{
		EndLockon();
		return;
	}

	FRotator NewRotation{ UKismetMathLibrary::FindLookAtRotation(
		CurrentLocation,TargetLocation)
	};
	Controller->SetControlRotation(NewRotation);
}

void ULockonComponent::StartLockon(float Radius)
{
	FHitResult OutResult;
	FVector CurrentLocation{ OwnerRef->GetActorLocation() };
	FCollisionQueryParams IgnoreParams{
		FName{TEXT("Ignore Collsiion Params")},
		false,
		OwnerRef
	};
	bool bHasFoundTarget{ GetWorld()->SweepSingleByChannel(OutResult,
		CurrentLocation,
		CurrentLocation,
		FQuat::Identity,
		ECollisionChannel::ECC_GameTraceChannel1,
		FCollisionShape::MakeSphere(Radius),
		IgnoreParams
	) };
	if (!bHasFoundTarget) { return; }
	CurrentTargetActor = OutResult.GetActor();
	/*UE_LOG(
		LogTemp,Warning,TEXT("Actor name is %s"),
		*OutResult.GetActor()->GetName()
	)*/
	if (!CurrentTargetActor->Implements<UEnemy>()) { return; }
	Controller->SetIgnoreLookInput(true);
	MovementComp->bOrientRotationToMovement = false;
	MovementComp->bUseControllerDesiredRotation = true;
	
	//抬高摄像头
	SpringArmComp->TargetOffset = FVector{ 0,0,100.f };

	IEnemy::Execute_OnSelect(CurrentTargetActor);

	OnUpdateTargetDelegate.Broadcast(CurrentTargetActor);
}


void ULockonComponent::EndLockon()
{
	IEnemy::Execute_OnDeSelect(CurrentTargetActor);

	CurrentTargetActor = nullptr;
	Controller->SetIgnoreLookInput(false);
	MovementComp->bOrientRotationToMovement = true;
	MovementComp->bUseControllerDesiredRotation = false;
	SpringArmComp->TargetOffset = FVector{ 0,0,0 };

	OnUpdateTargetDelegate.Broadcast(CurrentTargetActor);
}

void ULockonComponent::ToggleLockon(float Radius)
{
	if (!bCanToggleLockon) { return; }
	bCanToggleLockon = false;
	GetWorld()->GetTimerManager().SetTimer(ToggleLockonTimer, this, &ULockonComponent::OnToggleLockonTimertimeout, 1, false, 0.2f);
	if (IsValid(CurrentTargetActor))
	{
		EndLockon();
	}
	else
	{
		StartLockon(Radius);
	}
}

void ULockonComponent::OnToggleLockonTimertimeout()
{
	bCanToggleLockon = true;
}