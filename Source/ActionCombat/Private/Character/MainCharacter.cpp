// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/MainCharacter.h"
#include "Character/PlayerStatsComponent.h"
#include "Character/PlayerActionsComponent.h"
#include "Combat/BlockComponent.h"
#include "Combat/CombatComponent.h"
#include "Combat/LockonComponent.h"
#include "Combat/TraceComponent.h"


// Sets default values
AMainCharacter::AMainCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	PlayerStatsComp = CreateDefaultSubobject<UPlayerStatsComponent>(TEXT("PlayerStatsComp"));

	BlockComp= CreateDefaultSubobject<UBlockComponent>(TEXT("BlockComp"));

	CombatComp= CreateDefaultSubobject<UCombatComponent>(TEXT("CombatComp"));

	LockonComp= CreateDefaultSubobject<ULockonComponent>(TEXT("LockonComp"));

	TraceComp= CreateDefaultSubobject<UTraceComponent>(TEXT("TraceComp"));

	PlayerActionsComp= CreateDefaultSubobject<UPlayerActionsComponent>(TEXT("PlayerActionsComp"));
}

// Called when the game starts or when spawned
void AMainCharacter::BeginPlay()
{
	Super::BeginPlay();
	PlayerAnim = Cast<UPlayerAnimInstance>(
		GetMesh()->GetAnimInstance()
	);
}

// Called every frame
void AMainCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AMainCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

float AMainCharacter::GetDamage()
{
	return PlayerStatsComp->PlayerStats[EPlayerStat::Strength];
}

bool AMainCharacter::HasEnoughStamina(float cost)
{
	return PlayerStatsComp->PlayerStats[EPlayerStat::Stamina] >= cost;
}

void AMainCharacter::HandleDeath()
{
	PlayAnimMontage(DeathAnimationMontage);
	DisableInput(Cast<APlayerController>(GetController()));
}

void AMainCharacter::EndLockonWithActor(AActor* TargetActor)
{
	if (TargetActor != LockonComp->CurrentTargetActor) { return; }

	LockonComp->EndLockon();
}

bool AMainCharacter::CanTakeDamage(AActor* Attacker)
{
	if (PlayerActionsComp->bIsRollActive) { return false; }

	if (PlayerAnim->bIsBlocking) 
	{ 
		return BlockComp->Check(Attacker); 
	}
	return true;
}

void AMainCharacter::PlayHurtAnimation()
{
	GetController<APlayerController>()->ClientStartCameraShake(CameraShake);
	PlayAnimMontage(HurtAnimationMontage);
}

float AMainCharacter::PlayRollAnimation(UAnimMontage* RollAnim)
{
	return PlayAnimMontage(RollAnim);
}




