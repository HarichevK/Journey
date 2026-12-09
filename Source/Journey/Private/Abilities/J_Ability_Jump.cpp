// Fill out your copyright notice in the Description page of Project Settings.


#include "Abilities/J_Ability_Jump.h"
#include "GameFramework/Character.h"

void UJ_Ability_Jump::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
                                      const FGameplayAbilityActorInfo* ActorInfo,
                                      const FGameplayAbilityActivationInfo ActivationInfo,
                                      const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	if (!ActorInfo || !ActorInfo->OwnerActor.IsValid()) return;

	auto OwningChar = Cast<ACharacter>(ActorInfo->OwnerActor.Get());
	if (!OwningChar) return;

	if (OwningChar->CanJump())
	{
		OwningChar->Jump();
		CommitAbility(Handle, ActorInfo, ActivationInfo);
	}
	
	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}
