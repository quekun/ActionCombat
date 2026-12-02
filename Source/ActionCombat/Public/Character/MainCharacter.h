// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Interface/MainPlayer.h"
#include "Interface/Fighter.h"
#include "Animations/PlayerAnimInstance.h"

#include "MainCharacter.generated.h"

UCLASS()
class ACTIONCOMBAT_API AMainCharacter : public ACharacter ,public IMainPlayer,public IFighter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AMainCharacter();

	UPROPERTY(BlueprintReadWrite,EditAnywhere)
	TObjectPtr<class UPlayerStatsComponent> PlayerStatsComp;

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TObjectPtr<class UBlockComponent> BlockComp;

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TObjectPtr<class UCombatComponent> CombatComp;

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TObjectPtr<class ULockonComponent> LockonComp;

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TObjectPtr<class UTraceComponent> TraceComp;

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TObjectPtr<class UPlayerActionsComponent> PlayerActionsComp;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bIsUninterruptible{ false };

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<UPlayerAnimInstance> PlayerAnim;

	UPROPERTY(EditAnywhere)
	TObjectPtr<UAnimMontage> DeathAnimationMontage;

	UPROPERTY(EditAnywhere)
	TObjectPtr<UAnimMontage> HurtAnimationMontage;

	UPROPERTY(EditAnywhere)
	TSubclassOf<UCameraShakeBase> CameraShake;
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	virtual float GetDamage() override;

	virtual bool HasEnoughStamina(float cost) override;

	UFUNCTION(BlueprintCallable)
	void HandleDeath();

	virtual void EndLockonWithActor(AActor* TargetActor) override;

	virtual bool CanTakeDamage(AActor* Attacker) override;

	virtual void PlayHurtAnimation() override;

	virtual float PlayRollAnimation(UAnimMontage* RollAnim) override;

};
