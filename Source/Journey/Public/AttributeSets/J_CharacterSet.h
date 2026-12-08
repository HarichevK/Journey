// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "J_CharacterSet.generated.h"

/**
 * 
 */
UCLASS()
class JOURNEY_API UJ_CharacterSet : public UAttributeSet
{
	GENERATED_BODY()

protected:
	
	UPROPERTY(ReplicatedUsing = OnRep_MaxSpeed)
	FGameplayAttributeData MaxSpeed;
	
public:
	
	ATTRIBUTE_ACCESSORS_BASIC(UJ_CharacterSet, MaxSpeed);
	
protected:
	
	UFUNCTION()
	void OnRep_MaxSpeed(const FGameplayAttributeData& OldValue);

public:
	
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
};
