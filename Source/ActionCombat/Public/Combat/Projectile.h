// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Projectile.generated.h"

UCLASS()
class ACTIONCOMBAT_API AProjectile : public AActor
{
	GENERATED_BODY()
	
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UParticleSystem> HitTemplate;
	
	FTimerHandle DestroyTimer;

	UPROPERTY(EditAnywhere)
	float Damage{ 10.f };

public:	
	// Sets default values for this actor's properties
	AProjectile();
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable)
	void HandleOverlap(AActor *OtherActor);

	UFUNCTION()
	void DestroyProjectile();
};
