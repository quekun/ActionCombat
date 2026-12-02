// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/PlayerActionsComponent.h"
#include "Interface/MainPlayer.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"
// Sets default values for this component's properties
UPlayerActionsComponent::UPlayerActionsComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UPlayerActionsComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	CharacterRef = GetOwner<ACharacter>();
	if (CharacterRef) 
	{ 
		MovementComp = CharacterRef->GetCharacterMovement(); 

		if (CharacterRef->Implements<UMainPlayer>())
		{
			MainPlayerRef = Cast<IMainPlayer>(CharacterRef);
		}
	}

}


// Called every frame
void UPlayerActionsComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UPlayerActionsComponent::Sprint()
{
	if (!MainPlayerRef->HasEnoughStamina(SprintCost)) 
	{ 
		Walk();
		return; 
	}

	//没有移动不能消耗体力
	if (MovementComp->Velocity.Equals(FVector::ZeroVector,1)) { return; }

	MovementComp->MaxWalkSpeed = SprintSpeed;

	OnSprintPerformedDelagate.Broadcast(SprintCost);
}

void UPlayerActionsComponent::Walk()
{
	MovementComp->MaxWalkSpeed = WalkSpeed;
}

void UPlayerActionsComponent::Roll()
{
	if (bIsRollActive) { return; }
	if (!bCanRoll) { return; }

	if (!MainPlayerRef->HasEnoughStamina(RollStanimaCost)) { return; }

	bIsRollActive = true;
	
	OnRollPerformedDelegate.Broadcast(RollStanimaCost);

	FVector Direction{
		CharacterRef->GetCharacterMovement()->Velocity.Length() < 1 ?
		CharacterRef->GetActorForwardVector():
		CharacterRef->GetLastMovementInputVector()
	};

	FRotator NewRot{ UKismetMathLibrary::MakeRotFromX(Direction) };
	CharacterRef->SetActorRotation(NewRot);

	float Duration{ MainPlayerRef->PlayRollAnimation(RollAnimationMontage) };
	FTimerHandle RollTimer;
	CharacterRef->GetWorldTimerManager().SetTimer(
		RollTimer,
		this,
		&UPlayerActionsComponent::FinishRollAnim,
		Duration,
		false
	);
}

void UPlayerActionsComponent::FinishRollAnim()
{
	bIsRollActive = false;
}

