// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "InputActionValue.h"
#include "GameFramework/Character.h"
#include "GameplayEffectComponents/AbilitiesGameplayEffectComponent.h"
#include "J_Character.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UJ_CharacterSet;
class UJ_AbilityMove;
class UJ_CharacterInputActionsDataAsset;
class UInputMappingContext;

UCLASS()
class JOURNEY_API AJ_Character : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	
	AJ_Character(const FObjectInitializer& ObjectInitializer);

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	virtual void Falling() override;
	virtual void Landed(const FHitResult& Hit) override;
	
public:
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override {return AbilitySystemComponent;};
	
protected:
	
	UPROPERTY(EditDefaultsOnly)
	USpringArmComponent* SpringArm;
	
	UPROPERTY(EditDefaultsOnly)
	UCameraComponent* Camera;
	
	UPROPERTY(EditDefaultsOnly, Category = "Camera")
	FVector CameraOffset;
	
	UPROPERTY(EditDefaultsOnly, Category = "Camera", meta = (GetOptions = "GetSocketNames"))
	FName CameraSocketName = "head";

private:
	
	void UpdateCameraLocation();
	
protected:
	
	UPROPERTY(EditDefaultsOnly, Category = "AbilitySystem")
	UAbilitySystemComponent* AbilitySystemComponent;
	
	UPROPERTY(EditDefaultsOnly, Category = "AbilitySystem")
	TArray<FGameplayAbilitySpecConfig> StartupAbilities;
	
	UPROPERTY(EditDefaultsOnly, Category = "AbilitySystem")
	TArray<TSubclassOf<UGameplayEffect>> StartupEffects;
	
	UPROPERTY(EditDefaultsOnly, Category = "AbilitySystem")
	TSubclassOf<UGameplayEffect> InAirEffect;
	
private:
	
	FActiveGameplayEffectHandle InAirEffectHandle;
	
	void GiveStartupAbilities();
	
	void ApplyStartupEffects();
	
protected:
	
	UPROPERTY()
	UJ_CharacterSet* CharacterAttributeSet;
	
protected:
	
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputMappingContext* MappingContextDefault;
	
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UJ_CharacterInputActionsDataAsset* InputActionsDataAsset;
	
	void AddDefaultMappingContext();
	
	void OnMoveAction(const FInputActionValue& Input);
	void OnViewAction(const FInputActionValue& Input);
	void OnTraversalAction();
	
	void OnSprintActionStarted();
	void OnSprintActionEnded();
};
