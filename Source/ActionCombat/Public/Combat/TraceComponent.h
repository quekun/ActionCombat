// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "FTraceSockets.h"
#include "TraceComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ACTIONCOMBAT_API UTraceComponent : public UActorComponent
{
	GENERATED_BODY()


	TObjectPtr<USkeletalMeshComponent> SkeletalComp;

	UPROPERTY(EditAnywhere)
	TArray<FTraceSockets> TraceSockets;

	UPROPERTY(EditAnywhere)
	double BoxCollisionHeight{ 30.f };

	UPROPERTY(EditAnywhere)
	bool bDebugMode{ true };

	TArray<TObjectPtr<AActor>> TargetsToIgnore;

	UPROPERTY(EditAnywhere)
	TObjectPtr<UParticleSystem> HitParticle;
public:	
	// Sets default values for this component's properties
	UTraceComponent();

	bool bIsAttacking{ false };
protected:
	// Called when the game starts
	virtual void BeginPlay() override;



public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable)
	void HandleRestartAttack();

};
