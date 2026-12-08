// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/Components/J_CharacterMovement.h"

#include "AbilitySystemComponent.h"
#include "J_Tags.h"
#include "AttributeSets/J_CharacterSet.h"

float UJ_CharacterMovement::GetMaxSpeed() const
{

	auto AbilityComp = GetOwnerAbilitySystemComponent();
	if (!AbilityComp) return 0.0f;

	if (AbilityComp->HasMatchingGameplayTag(J_Tags::State_Movement_Blocked))
	{
		return 0.0f;
	}

	const UJ_CharacterSet* AttrSetBase = 
		Cast<UJ_CharacterSet>(AbilityComp->GetAttributeSet(UJ_CharacterSet::StaticClass()));
	
	if (!AttrSetBase) return 0.0f;
	
	return AttrSetBase->GetMaxSpeed();
}

void UJ_CharacterMovement::UseTraversal()
{
	auto AbilityComp = GetOwnerAbilitySystemComponent();
	if (!AbilityComp) return;
	
	AbilityComp->TryActivateAbilitiesByTag(J_Tags::Ability_Movement_Jump.GetTag().GetSingleTagContainer());
}

UAbilitySystemComponent* UJ_CharacterMovement::GetOwnerAbilitySystemComponent() const
{
	auto Owner = GetOwner();
	if (!Owner) return nullptr;

	return Owner->GetComponentByClass<UAbilitySystemComponent>();
}
