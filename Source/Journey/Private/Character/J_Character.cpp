// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/J_Character.h"

#include "AbilitySystemComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "J_Tags.h"
#include "AttributeSets/J_CharacterSet.h"
#include "Character/Components/J_CharacterMovement.h"
#include "Input/J_CharacterInputActionsDataAsset.h"


AJ_Character::AJ_Character(const FObjectInitializer& ObjectInitializer) 
: Super(ObjectInitializer.SetDefaultSubobjectClass(CharacterMovementComponentName, UJ_CharacterMovement::StaticClass()))
{
	AbilitySystemComponent = CreateDefaultSubobject<UAbilitySystemComponent>("AbilitySystemComponent");
	
	AttributeSetBase = CreateDefaultSubobject<UJ_CharacterSet>("CharacterSet");
}

void AJ_Character::GiveStartupAbilities()
{
	for (const FGameplayAbilitySpecConfig& SpecConfig : StartupAbilities)
	{
		FGameplayAbilitySpec Spec =
			AbilitySystemComponent->BuildAbilitySpecFromClass(SpecConfig.Ability,
			                                                  SpecConfig.LevelScalableFloat.AsInteger(0),
			                                                  SpecConfig.InputID);

		AbilitySystemComponent->GiveAbility(Spec);
	}
}

void AJ_Character::ApplyStartupEffects()
{
	if (!AbilitySystemComponent) return;
	
	for (TSubclassOf<UGameplayEffect> EffectClass : StartupEffects)
	{
		auto Context = AbilitySystemComponent->MakeEffectContext();

		FGameplayEffectSpecHandle EffectSpecHandle = AbilitySystemComponent->
			MakeOutgoingSpec(EffectClass, 1.f, Context);
		
		if (!EffectSpecHandle.IsValid()) continue;
		
		AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*EffectSpecHandle.Data);
	}
}

void AJ_Character::BeginPlay()
{
	Super::BeginPlay();

	if (HasAuthority())
	{
		GiveStartupAbilities();
		ApplyStartupEffects();
	}
}

void AJ_Character::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AJ_Character::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	AddDefaultMappingContext();

	auto EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (!EIC) return;

	EIC->BindAction(InputActionsDataAsset->Move, ETriggerEvent::Triggered, this, &AJ_Character::OnMoveAction);
	EIC->BindAction(InputActionsDataAsset->View, ETriggerEvent::Triggered, this, &AJ_Character::OnViewAction);
}

void AJ_Character::AddDefaultMappingContext()
{
	auto PC = GetController<APlayerController>();
	if (!PC) return;

	auto LocalPlayer = PC->GetLocalPlayer();
	if (!LocalPlayer) return;

	auto Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	if (!Subsystem) return;

	Subsystem->AddMappingContext(MappingContextDefault, 0);
}

void AJ_Character::OnMoveAction(const FInputActionValue& Input)
{
	if (AbilitySystemComponent->HasMatchingGameplayTag(J_Tags::State_Movement_Blocked)) return;
	
	const FVector ForwardVector = GetActorForwardVector();
	const FVector RightVector = GetActorRightVector();
	const FVector2D InputVector = Input.Get<FVector2D>();
	
	AddMovementInput(ForwardVector, InputVector.Y);
	AddMovementInput(RightVector, InputVector.X);
}

void AJ_Character::OnViewAction(const FInputActionValue& Input)
{
	if (AbilitySystemComponent->HasMatchingGameplayTag(J_Tags::State_Movement_Blocked)) return;

	const FVector2D InputVector = Input.Get<FVector2D>();
	
	AddControllerYawInput(InputVector.X);
	AddControllerPitchInput(-InputVector.Y);
	
}
