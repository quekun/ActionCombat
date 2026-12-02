// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/BossCharacter.h"
#include "Character/BossStatsComponent.h"
#include "Character/PlayerStatsComponent.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Combat/BossProjectileComponent.h"
#include "Combat/CombatComponent.h"
#include "Character/MainCharacter.h"
#include "Components/CapsuleComponent.h"
#include "BrainComponent.h"
#include "Interface/MainPlayer.h"

// Sets default values
ABossCharacter::ABossCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	BossStatsComp = CreateDefaultSubobject<UBossStatsComponent>(TEXT("BossStatsComp"));
	CombatComp = CreateDefaultSubobject<UCombatComponent>(TEXT("CombatComp"));
}

// Called when the game starts or when spawned
void ABossCharacter::BeginPlay()
{
	Super::BeginPlay();
	BlackboardComp = GetController<AAIController>()->GetBlackboardComponent();
	BlackboardComp->SetValueAsEnum(
		TEXT("CurrentState"),
		static_cast<uint8>(InitialState)
	);
	GetWorld()->GetFirstPlayerController()
		->GetPawn<AMainCharacter>()
		->PlayerStatsComp
		->OnZeroHealthDelegate
		.AddDynamic(this, &ABossCharacter::HandlePlayerDeath);
}

// Called every frame
void ABossCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ABossCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void ABossCharacter::DetectPawn(APawn* PawnDetected, APawn* PawnToDetect)
{
	EBossStat_1 CurrentState{
		static_cast<EBossStat_1>(BlackboardComp->GetValueAsEnum(TEXT("CurrentState")))
	};
	
	if (CurrentState != EBossStat_1::Idle)
	{
		return;
	}

	if (PawnDetected != PawnToDetect) { return; }

	BlackboardComp->SetValueAsEnum(
		TEXT("CurrentState"),
		static_cast<uint8>(EBossStat_1::Range)
	);
}

float ABossCharacter::GetDamage()
{
	return BossStatsComp->BossStats[EBossStat_2::Strength];
}

void ABossCharacter::MeleeAttack()
{
	CombatComp->RandomAttack();
}

float ABossCharacter::GetAnimDuration()
{
	return CombatComp->AnimDuration;
}

float ABossCharacter::GetMeleeRange()
{
	return BossStatsComp->BossStats[EBossStat_2::MeleeRange];
}

void ABossCharacter::HandlePlayerDeath()
{
	// ÇÐ»»µ½ Idle ×´Ì¬
	if (IsValid(BlackboardComp))
	{
		BlackboardComp->SetValueAsEnum(
			TEXT("CurrentState"),
			static_cast<uint8>(EBossStat_1::GameOver)
		);
	}
}
	
void ABossCharacter::HandleDeath()
{
	float Duration{ PlayAnimMontage(DeathAnimationMontage) };
	GetController<AAIController>()->GetBrainComponent()->StopLogic(TEXT("Boss Died"));
	FindComponentByClass<UCapsuleComponent>()
		->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	FTimerHandle DeathAnimTimerHandle;
	GetWorldTimerManager().SetTimer(
		DeathAnimTimerHandle,
		this,
		&ABossCharacter::FinishDeathAnim,
		Duration,
		false
	);

	IMainPlayer* MainPlayerRef{ 
		Cast<IMainPlayer>(GetWorld()->GetFirstPlayerController()
			->GetPawn())
	};

	if (!MainPlayerRef) { return; }
	MainPlayerRef->EndLockonWithActor(this);
}

void ABossCharacter::FinishDeathAnim()
{
	Destroy();
}

bool ABossCharacter::CanTakeDamage(AActor* Attacker)
{
	return true;
}




