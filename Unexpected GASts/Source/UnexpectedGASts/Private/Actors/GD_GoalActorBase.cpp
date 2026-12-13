// Gondos Daniel all rights reserved.


#include "Actors/GD_GoalActorBase.h"

#include "AbilitySystemComponent.h"
#include "GD_GameplayTags.h"
#include "AbilitySystem/GD_AbilitySystemComponent.h"
#include "AbilitySystem/GD_AttributeSet.h"
#include "Characters/Components/GD_CharacterWidgetComponent.h"
#include "Components/WidgetComponent.h"


AGD_GoalActorBase::AGD_GoalActorBase()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;
	
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>("Static Mesh");
	SetRootComponent(StaticMesh);
	
	AttributeWidget = CreateDefaultSubobject<UGD_CharacterWidgetComponent>("AttributeWidget");
	AttributeWidget->SetupAttachment(GetRootComponent());
	AttributeWidget->SetWidgetSpace(EWidgetSpace::Screen);
	AttributeWidget->SetDrawSize(FVector2D(300.0f, 30.0f));
	AttributeWidget->SetRelativeLocation(FVector(0.0f, 0.0f, 600.0f));
	
	AbilitySystemComponent = CreateDefaultSubobject<UGD_AbilitySystemComponent>("AbilitySystemComponent");
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);
	
	AttributeSet = CreateDefaultSubobject<UGD_AttributeSet>("AttributeSet");
}

void AGD_GoalActorBase::BeginPlay()
{
	Super::BeginPlay();
	
	if (!GetAbilitySystemComponent() || !HasAuthority()) return;
	
	checkf(TeamType != ETeamType::Unknown, TEXT("Unexpected Team Type"));
	checkf(!SpawnPoints.IsEmpty(), TEXT("There are no SpawnPoints for this Actor"));

	//this runs on server
	GetAbilitySystemComponent()->InitAbilityActorInfo(this, this);
	GetASCInitializedDelegate().Broadcast(GetAbilitySystemComponent(), GetAttributeSet());
	InitializeAttributes(InitializeAttributeEffect);
}

void AGD_GoalActorBase::InitializeAttributes(TSubclassOf<UGameplayEffect> EffectsToInitializeFrom)
{
	if (!GetAbilitySystemComponent()) return;
	checkf(EffectsToInitializeFrom, TEXT("EffectsToInitializeFrom not set"));

	FGameplayEffectContextHandle ContextHandle = GetAbilitySystemComponent()->MakeEffectContext();
	FGameplayEffectSpecHandle SpecHandle = GetAbilitySystemComponent()->MakeOutgoingSpec(EffectsToInitializeFrom, 1.f, ContextHandle);
	
	GetAbilitySystemComponent()->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
}

bool AGD_GoalActorBase::IsAlive() const
{
	const UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	
	return ASC && !ASC->HasMatchingGameplayTag(GASTags::States::Dead);
}

void AGD_GoalActorBase::ResetAttributes()
{
	if (!HasAuthority()) return;
	
	InitializeAttributes(InitializeAttributeEffect);
}




