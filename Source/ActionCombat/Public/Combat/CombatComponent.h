// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CombatComponent.generated.h"


DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(
	FOnAttackPerformedSignature,
	float, AttackStanimaCost
);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ACTIONCOMBAT_API UCombatComponent : public UActorComponent
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	TArray<TObjectPtr<UAnimMontage>> AttackAnimtaions;

	UPROPERTY(VisibleAnywhere)
	int32 ComboCount{ 0 };

	UPROPERTY(EditAnywhere)
	float AttackStanimaCost{ 5.f };

	

public:	
	// Sets default values for this component's properties
	UCombatComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable)
	void ComboAttack();

	UPROPERTY(BlueprintReadWrite, VisibleAnywhere)
	bool bCanAttack{ true };

	UPROPERTY(BlueprintReadWrite, VisibleAnywhere)
	TObjectPtr<ACharacter> Characteref;

	UFUNCTION(BlueprintCallable)
	void HandleRestartAttack();

	void RandomAttack();

	UPROPERTY(BlueprintAssignable)
	FOnAttackPerformedSignature OnAttackPerformedDelegate;

	float AnimDuration;
};
