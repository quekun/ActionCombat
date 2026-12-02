// Fill out your copyright notice in the Description page of Project Settings.


#include "Combat/TraceComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Interface/Fighter.h"
#include "Engine/DamageEvents.h"
#include "Kismet/GameplayStatics.h"

// Sets default values for this component's properties
UTraceComponent::UTraceComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UTraceComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	SkeletalComp = GetOwner()->FindComponentByClass<USkeletalMeshComponent>();

}


// Called every frame
void UTraceComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
	if (!bIsAttacking) { return; }

	TArray<FHitResult> AllResults;

	for(auto TraceSocket: TraceSockets)
	{
		
		if (!SkeletalComp->DoesSocketExist(TraceSocket.Start) 
			|| !SkeletalComp->DoesSocketExist(TraceSocket.End) 
			|| !SkeletalComp->DoesSocketExist(TraceSocket.Rotation)
		)
		{
			UE_LOG(LogTemp,Error,TEXT("One of the sockets does not exist in the Skeletal Mesh Component"));
			return;
		}

		FVector StartSocketLocation{ SkeletalComp->GetSocketLocation(TraceSocket.Start) };
		FVector EndSocketLocation{ SkeletalComp->GetSocketLocation(TraceSocket.End) };
		FQuat ShapeRotation{ SkeletalComp->GetSocketQuaternion(TraceSocket.Rotation) };

		
		double Distance{
			FVector::Distance(StartSocketLocation,EndSocketLocation)
		};
		FVector BoxHalfExtent{
			BoxCollisionHeight,BoxCollisionHeight,Distance
		};
		BoxHalfExtent /= 2;
		FCollisionQueryParams IgnoreParams{
			FName{TEXT("Ignore Collsiion Params")},
			false,
			GetOwner()
		};

		FCollisionShape Box{ FCollisionShape::MakeBox(BoxHalfExtent) };

		TArray<FHitResult> OutResults;

		bool bHasFoundTargets{ GetWorld()->SweepMultiByChannel(
			OutResults,
			StartSocketLocation,
			EndSocketLocation,
			ShapeRotation,
			ECC_GameTraceChannel1,
			Box,
			IgnoreParams
		) };

		for(const FHitResult& Hit: OutResults)
		{
			AllResults.Add(Hit);
		}

		if (bDebugMode)
		{
			FVector CenterPoint{ UKismetMathLibrary::VLerp(
				StartSocketLocation,EndSocketLocation,0.5f)
			};
			UKismetSystemLibrary::DrawDebugBox(
				GetWorld(),
				CenterPoint,
				Box.GetExtent(),
				bHasFoundTargets ? FLinearColor::Green : FLinearColor::Red,
				ShapeRotation.Rotator(),
				2.f,
				1.f
			);
		}

		
	}

	if (AllResults.Num() == 0) { return; }
	FDamageEvent TargetAttackEvent;
	IFighter* FighterRef{ Cast<IFighter>(GetOwner()) };
	if (FighterRef)
	{
		for (const FHitResult& Hit : AllResults)
		{
			AActor* TargetActor{ Hit.GetActor() };
			if (TargetsToIgnore.Contains(TargetActor)) { return; }

			TargetActor->TakeDamage(
				FighterRef->GetDamage(),
				TargetAttackEvent,
				GetOwner()->GetInstigatorController(),
				GetOwner()
			);
			TargetsToIgnore.AddUnique(TargetActor);


			if (Cast<IFighter>(TargetActor)->CanTakeDamage(GetOwner()))
			{
				UGameplayStatics::SpawnEmitterAtLocation(
					GetWorld(),
					HitParticle,
					Hit.ImpactPoint
				);
			}
		}
	}
}


void UTraceComponent::HandleRestartAttack()
{
	TargetsToIgnore.Empty();
}