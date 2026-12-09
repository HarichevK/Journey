// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "J_Ability_Sprint.generated.h"

/**
 * 
 */
UCLASS()
class JOURNEY_API UJ_Ability_Sprint : public UGameplayAbility
{
	GENERATED_BODY()
	
public:
	
	UJ_Ability_Sprint();
	
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;

protected:
	
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> SprintEffectClass;

	UFUNCTION()
	void OnSprintEndEventReceived(FGameplayEventData Payload);
private:
	
	FActiveGameplayEffectHandle SprintEffectHandle;
	
};


