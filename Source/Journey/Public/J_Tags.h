// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTags.h"
#include "NativeGameplayTags.h"

namespace J_Tags
{
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Movement_Blocked)
	
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Attribute_MaxSpeed)
	
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Movement_Jump)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Movement_Sprint)
	
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Movement_EndSprint)
}
