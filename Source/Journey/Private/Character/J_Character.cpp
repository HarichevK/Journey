// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/J_Character.h"

#include "AbilitySystemComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "J_Tags.h"
#include "AttributeSets/J_CharacterSet.h"
#include "Camera/CameraComponent.h"
#include "Character/Components/J_CharacterMovement.h"
#include "GameFramework/SpringArmComponent.h"
#include "Input/J_CharacterInputActionsDataAsset.h"


AJ_Character::AJ_Character(const FObjectInitializer& ObjectInitializer) 
: Super(ObjectInitializer.SetDefaultSubobjectClass(CharacterMovementComponentName, UJ_CharacterMovement::StaticClass()))
{
	AbilitySystemComponent = CreateDefaultSubobject<UAbilitySystemComponent>("AbilitySystemComponent");
	
	CharacterAttributeSet = CreateDefaultSubobject<UJ_CharacterSet>("CharacterSet");

	SpringArm = CreateDefaultSubobject<USpringArmComponent>("SpringArm");
	SpringArm->bUsePawnControlRotation = true;
	SpringArm->TargetArmLength = 0.f;
	SpringArm->bEnableCameraRotationLag = true;
	SpringArm->CameraRotationLagSpeed = 20.f;
	SpringArm->bDoCollisionTest = false;
	SpringArm->SetupAttachment(GetMesh());
	
	Camera = CreateDefaultSubobject<UCameraComponent>("Camera");
	Camera->bUsePawnControlRotation = false;
	Camera->SetupAttachment(SpringArm);
	
	CameraOffset = {0.f, 20.f, 0.f};
}

void AJ_Character::UpdateCameraLocation()
{
	if (!GetMesh() || !SpringArm) return;
	
	const FVector HeadLocation = GetMesh()->GetSocketLocation(CameraSocketName);
	SpringArm->SetWorldLocation(HeadLocation);
	SpringArm->AddLocalOffset(CameraOffset);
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

	check(InAirEffect);
	
	if (HasAuthority())
	{
		GiveStartupAbilities();
		ApplyStartupEffects();
	}
}

void AJ_Character::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (IsLocallyControlled())
	{
		UpdateCameraLocation();
	}
	
}

void AJ_Character::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	AddDefaultMappingContext();

	auto EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (!EIC) return;

	EIC->BindAction(InputActionsDataAsset->Move, ETriggerEvent::Triggered, this, &AJ_Character::OnMoveAction);
	EIC->BindAction(InputActionsDataAsset->View, ETriggerEvent::Triggered, this, &AJ_Character::OnViewAction);
	EIC->BindAction(InputActionsDataAsset->Traversal, ETriggerEvent::Triggered, this, &AJ_Character::OnTraversalAction);
	EIC->BindAction(InputActionsDataAsset->Sprint, ETriggerEvent::Started, this, &AJ_Character::OnSprintActionStarted);
	EIC->BindAction(InputActionsDataAsset->Sprint, ETriggerEvent::Completed, this, &AJ_Character::OnSprintActionEnded);
}

void AJ_Character::Falling()
{
	Super::Falling();

	if (!AbilitySystemComponent) return;
	
	auto ContextHandle = AbilitySystemComponent->MakeEffectContext();
	auto Spec = AbilitySystemComponent->MakeOutgoingSpec(InAirEffect, 1.f, ContextHandle);

	InAirEffectHandle = AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(
		*Spec.Data.Get());
}

void AJ_Character::Landed(const FHitResult& Hit)
{
	Super::Landed(Hit);

	if (!AbilitySystemComponent) return;
	
	AbilitySystemComponent->RemoveActiveGameplayEffect(InAirEffectHandle);
	InAirEffectHandle.Invalidate();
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

void AJ_Character::OnTraversalAction()
{
	auto CharMov = GetCharacterMovement<UJ_CharacterMovement>();
	if (!CharMov) return;
	
	CharMov->UseTraversal();
}

void AJ_Character::OnSprintActionStarted()
{
	if (!AbilitySystemComponent) return;
	
	AbilitySystemComponent->TryActivateAbilitiesByTag(J_Tags::Ability_Movement_Sprint.GetTag().GetSingleTagContainer());
}

void AJ_Character::OnSprintActionEnded()
{
	if (!AbilitySystemComponent) return;
	
	FGameplayEventData Payload;
	Payload.EventTag = J_Tags::Event_Movement_EndSprint.GetTag();
	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(this, Payload.EventTag, Payload);
}
