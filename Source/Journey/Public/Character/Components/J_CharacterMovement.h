// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "J_CharacterMovement.generated.h"


class UAbilitySystemComponent;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class JOURNEY_API UJ_CharacterMovement : public UCharacterMovementComponent
{
	GENERATED_BODY()

public:
	
	virtual float GetMaxSpeed() const override;
	
	void UseTraversal();
	
	UAbilitySystemComponent* GetOwnerAbilitySystemComponent() const;
};
