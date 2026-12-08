// Fill out your copyright notice in the Description page of Project Settings.


#include "AttributeSets/J_CharacterSet.h"

#include "Net/UnrealNetwork.h"

void UJ_CharacterSet::OnRep_MaxSpeed(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UJ_CharacterSet, MaxSpeed, OldValue);
}

void UJ_CharacterSet::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME_CONDITION_NOTIFY(UJ_CharacterSet, MaxSpeed, COND_None, REPNOTIFY_Always);
	
}
