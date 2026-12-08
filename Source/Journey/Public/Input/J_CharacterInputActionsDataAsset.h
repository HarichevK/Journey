// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "J_CharacterInputActionsDataAsset.generated.h"

class UInputAction;
/**
 * 
 */
UCLASS()
class JOURNEY_API UJ_CharacterInputActionsDataAsset : public UDataAsset
{
	GENERATED_BODY()
	
public:
	
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* Move;
		
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* View;
	
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* Traversal;
	
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* Sprint;
	
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* Crouch;
	
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* Interact;
	
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* Pause;
};
