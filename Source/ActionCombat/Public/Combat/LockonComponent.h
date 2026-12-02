// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"


#include "LockonComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(
	FOnUpdateTargetSignature,
	AActor*, NewTargetRef
);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ACTIONCOMBAT_API ULockonComponent : public UActorComponent
{
	GENERATED_BODY()

	TObjectPtr<ACharacter> OwnerRef;
	TObjectPtr<APlayerController> Controller;
	TObjectPtr<class UCharacterMovementComponent> MovementComp;
	TObjectPtr<class USpringArmComponent> SpringArmComp;
	

public:	
	// Sets default values for this component's properties
	ULockonComponent();


protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable)
	void StartLockon(float Radius = 750.f);
	
	

	UFUNCTION(BlueprintCallable)
	void ToggleLockon(float Radius=750.f);

	UPROPERTY(BlueprintReadWrite,EditAnywhere)
	double BreakDistance{ 1000.f };

	bool bCanToggleLockon{ true };
	FTimerHandle ToggleLockonTimer;
	void OnToggleLockonTimertimeout();
public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<AActor> CurrentTargetActor;

	UPROPERTY(BlueprintAssignable)
	FOnUpdateTargetSignature OnUpdateTargetDelegate;

	UFUNCTION(BlueprintCallable)
	void EndLockon();
};
