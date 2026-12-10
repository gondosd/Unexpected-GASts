// Copyright Daniel Göndös 2026

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/Character.h"
#include "Interfaces/GD_GASInterface.h"
#include "GD_BaseCharacter.generated.h"

class UGD_CharacterWidgetComponent;

namespace GASActorTags
{
	extern UNEXPECTEDGASTS_API const FName Player;
}

struct FOnAttributeChangeData;
class UAttributeSet;
class UGameplayEffect;
class UGameplayAbility;

//DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FASCInitialized, UAbilitySystemComponent*, ASC, UAttributeSet*, AS);

UCLASS(Abstract)
class UNEXPECTEDGASTS_API AGD_BaseCharacter : public ACharacter, public IGD_GASInterface
{
	GENERATED_BODY()

public:
	AGD_BaseCharacter();
	virtual void NotifyControllerChanged() override;

	//virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override { return nullptr; }
	virtual UAttributeSet* GetAttributeSet() const { return nullptr; }
	virtual FASCInitialized& GetASCInitializedDelegate() override {return OnASCInitialized;}

	bool IsAlive() const;
	
	UFUNCTION(BlueprintCallable, Category = "GAS|Attributes")
	void ResetAttributes();
	
	UFUNCTION(BlueprintImplementableEvent)
	void RotateToTarget_BP(AActor* RotateTarget);
	
protected:
	void GiveStartupAbilities();
	void InitializeAttributes(TSubclassOf<UGameplayEffect> EffectsToInitializeFrom);

public:
	UPROPERTY(BlueprintAssignable)
	FASCInitialized OnASCInitialized;
	
	UPROPERTY(EditAnywhere, Category = "GAS|AI")
	float SearchRange = 1000.f;
	
protected:
	UPROPERTY(EditDefaultsOnly, Category = "GAS|Effects")
	TSubclassOf<UGameplayEffect> InitializeAttributeEffect;

private:
	UPROPERTY(EditDefaultsOnly, Category = "GAS|Abilities")
	TArray<TSubclassOf<UGameplayAbility>> Abilities;
	
	UPROPERTY(VisibleAnywhere, Category = "GAS|Attributes")
	TObjectPtr<UGD_CharacterWidgetComponent> AttributeWidget;
	
};
