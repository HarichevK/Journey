// Fill out your copyright notice in the Description page of Project Settings.


#include "Abilities/J_Ability_Sprint.h"

#include "AbilitySystemComponent.h"
#include "J_Tags.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "Abilities/Tasks/AbilityTask_WaitInputPress.h"

inline void UJ_Ability_Sprint::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
                                               const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
                                               const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo();
	if (!ASC) return;

	FGameplayEffectContextHandle ContextHandle = ASC->MakeEffectContext();

	FGameplayEffectSpecHandle SprintSpec = ASC->MakeOutgoingSpec(SprintEffectClass, 1, ContextHandle);
	
	SprintEffectHandle =  ASC->ApplyGameplayEffectSpecToSelf(*SprintSpec.Data.Get());
	
	UAbilityTask_WaitGameplayEvent* WaitEventTask = 
		UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, J_Tags::Event_Movement_EndSprint.GetTag());
	
	if (!WaitEventTask)
	{
		CancelAbility(Handle, ActorInfo, ActivationInfo, true);
		return;
	}
	
	WaitEventTask->EventReceived.AddDynamic(this, &UJ_Ability_Sprint::OnSprintEndEventReceived);
	WaitEventTask->Activate();
}

inline void UJ_Ability_Sprint::EndAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
	
	UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo();
	if (!ASC) return;
	
	ASC->RemoveActiveGameplayEffect(SprintEffectHandle);
}

void UJ_Ability_Sprint::OnSprintEndEventReceived(FGameplayEventData Payload)
{
	CancelAbility(
		GetCurrentAbilitySpecHandle(), 
		GetCurrentActorInfo(), 
		GetCurrentActivationInfo(),
		true);
}
