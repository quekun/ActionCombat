// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PlayerActionsComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(
	FOnSprintPerformedSignature,
	float, SprintStanimaCost
);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(
	FOnRollPerformedSignature,
	float, RollStanimaCost
);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ACTIONCOMBAT_API UPlayerActionsComponent : public UActorComponent
{
	GENERATED_BODY()

	ACharacter* CharacterRef;

	class IMainPlayer* MainPlayerRef;

	class UCharacterMovementComponent* MovementComp;

	UPROPERTY(EditAnywhere)
	float SprintCost{ 0.5f };

	UPROPERTY(EditAnywhere)
	float SprintSpeed{ 1000.f };

	UPROPERTY(EditAnywhere)
	float WalkSpeed{ 500.f };

	UPROPERTY(EditAnywhere)
	TObjectPtr<UAnimMontage> RollAnimationMontage;

	UPROPERTY(EditAnywhere)
	float RollStanimaCost{ 10.f };

	

public:	
	// Sets default values for this component's properties
	UPlayerActionsComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable)
	void Sprint();

	UFUNCTION(BlueprintCallable)
	void Walk();

	UFUNCTION(BlueprintCallable)
	void Roll();

	UPROPERTY(BlueprintAssignable)
	FOnSprintPerformedSignature OnSprintPerformedDelagate;

	UPROPERTY(BlueprintAssignable)
	FOnRollPerformedSignature OnRollPerformedDelegate;

	void FinishRollAnim();

	bool bIsRollActive{ false };

	UPROPERTY(BlueprintReadWrite, VisibleAnywhere)
	bool bCanRoll{ true };
};
