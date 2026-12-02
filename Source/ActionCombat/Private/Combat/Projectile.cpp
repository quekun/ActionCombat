// Fill out your copyright notice in the Description page of Project Settings.


#include "Combat/Projectile.h"
#include "GameFramework/Character.h"
#include "Particles/ParticleSystemComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Components/SphereComponent.h"
#include "Engine/DamageEvents.h"
// Sets default values
AProjectile::AProjectile()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AProjectile::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AProjectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AProjectile::HandleOverlap(AActor* OtherActor)
{
	ACharacter* Player{ Cast<ACharacter>(OtherActor) };
	if (!IsValid(Player)) { return; }

	if (!Player->IsPlayerControlled()) { return; }

	FDamageEvent TargetAttackEvent;
	Player->TakeDamage(
		Damage,
		TargetAttackEvent,
		GetInstigatorController(),
		this
	);

	if (UParticleSystemComponent* ParticleComp{ FindComponentByClass<UParticleSystemComponent>() })
	{
		ParticleComp->SetTemplate(HitTemplate);
	}

	if (UMovementComponent* MovementComp{ FindComponentByClass<UMovementComponent>() })
	{
		MovementComp->StopMovementImmediately();
	}

	if (USphereComponent* SphereComp{ FindComponentByClass<USphereComponent>() })
	{
		SphereComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}

	GetWorldTimerManager().SetTimer(DestroyTimer, this, &AProjectile::DestroyProjectile,
		0.5f, false);
}

void AProjectile::DestroyProjectile()
{
	Destroy();
}

