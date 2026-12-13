// Gondos Daniel all rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "FrontendTypes/GD_EnumTypes.h"
#include "GameFramework/Actor.h"
#include "Interfaces/GD_GASInterface.h"
#include "GD_GoalActorBase.generated.h"

enum class ETeamType : uint8;
class APlayerStart;
class UGameplayEffect;
class UGD_CharacterWidgetComponent;
class UAttributeSet;

//DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FASCInitialized, UAbilitySystemComponent*, ASC, UAttributeSet*, AS);

UCLASS(Abstract)
class UNEXPECTEDGASTS_API AGD_GoalActorBase : public AActor, public IGD_GASInterface
{
	GENERATED_BODY()

public:
	AGD_GoalActorBase();

protected:
	virtual void BeginPlay() override;

public:
	virtual FASCInitialized& GetASCInitializedDelegate() override {return OnASCInitialized;}
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const  override {return AbilitySystemComponent;};
	virtual UAttributeSet* GetAttributeSet() const { return AttributeSet; }

	bool IsAlive() const;
	
	UFUNCTION(BlueprintCallable, Category = "GAS|Attributes")
	void ResetAttributes();
	
protected:
	
	void InitializeAttributes(TSubclassOf<UGameplayEffect> EffectsToInitializeFrom);

public:
	UPROPERTY(EditAnywhere, Category = "Spawning")
	ETeamType TeamType = ETeamType::Unknown;
	
	UPROPERTY(EditAnywhere, Category = "Spawning")
	TArray<APlayerStart*> SpawnPoints;
	
private:	
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> StaticMesh;
	
	UPROPERTY(VisibleAnywhere, Category = "GAS|Attributes")
	TObjectPtr<UGD_CharacterWidgetComponent> AttributeWidget;
	
	UPROPERTY(BlueprintAssignable)
	FASCInitialized OnASCInitialized;
	
	UPROPERTY(VisibleAnywhere, Category = "GAS|Abilities")
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
	
	UPROPERTY()
	TObjectPtr<UAttributeSet> AttributeSet;
	
protected:
	UPROPERTY(EditDefaultsOnly, Category = "GAS|Effects")
	TSubclassOf<UGameplayEffect> InitializeAttributeEffect;
	
};
