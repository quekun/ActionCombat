// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/LookAtPlayerComponent.h"
#include "Kismet/KismetMathLibrary.h"

// Sets default values for this component's properties
ULookAtPlayerComponent::ULookAtPlayerComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void ULookAtPlayerComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
}


// Called every frame
void ULookAtPlayerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	// ...
	if (!bCanRotate) { return; }

	APawn* PawnRef{ GetWorld()->GetFirstPlayerController()->GetPawn() };

	PlayerLocation = PawnRef->GetActorLocation();

	CurrentLocation = GetOwner()->GetActorLocation();

	PlayerRotation = PawnRef->GetActorRotation();

	CurrentRotation = GetOwner()->GetActorRotation();

	FRotator TargetRotation{ UKismetMathLibrary::FindLookAtRotation(
		CurrentLocation,PlayerLocation
	) };

	FRotator NewRotation{ UKismetMathLibrary::RInterpTo_Constant(
		CurrentRotation,
		TargetRotation,
		GetWorld()->DeltaTimeSeconds,
		RotationSpeed
	) };

	GetOwner()->SetActorRotation(FRotator(CurrentRotation.Pitch,
		NewRotation.Yaw, CurrentRotation.Roll));
}

