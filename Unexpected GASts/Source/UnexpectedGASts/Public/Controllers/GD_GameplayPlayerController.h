// Copyright Daniel Göndös 2026

#pragma once

#include "CoreMinimal.h"
#include "GD_PlayerControllerBase.h"
#include "GD_GameplayPlayerController.generated.h"


class UFrontendGameUserSettings;
struct FGameplayTag;
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;

UCLASS(Abstract)
class UNEXPECTEDGASTS_API AGD_GameplayPlayerController : public AGD_PlayerControllerBase
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

private:
	UPROPERTY(Transient)
	TObjectPtr<UFrontendGameUserSettings> CachedUserSettings;
	
	
	UPROPERTY(EditDefaultsOnly, Category = "GD|Input|Movement")
	TObjectPtr<UInputAction> JumpAction;
	
	UPROPERTY(EditDefaultsOnly, Category = "GD|Input|Movement")
	TObjectPtr<UInputAction> MoveAction;
	
	UPROPERTY(EditDefaultsOnly, Category = "GD|Input|Movement")
	TObjectPtr<UInputAction> LookAction;
	
	UPROPERTY(EditDefaultsOnly, Category = "GD|Input|Movement")
	TObjectPtr<UInputAction> OpenMenuAction;
	
	UPROPERTY(EditDefaultsOnly, Category = "GD|Input|Abilities")
	TObjectPtr<UInputAction> PrimaryAction;
	
	UPROPERTY(EditDefaultsOnly, Category = "GD|Input|Abilities")
	TObjectPtr<UInputAction> SecondaryAction;
	
	UPROPERTY(EditDefaultsOnly, Category = "GD|Input|Abilities")
	TObjectPtr<UInputAction> TertiaryAction;
	
	UPROPERTY(EditDefaultsOnly, Category = "GD|Input|Abilities")
	TObjectPtr<UInputAction> DashAction;
	
	UPROPERTY(EditDefaultsOnly, Category = "GD|Input|Abilities")
	TObjectPtr<UInputAction> EmoteAction;
	
	UPROPERTY(EditDefaultsOnly, Category = "GD|Input|Abilities")
	TObjectPtr<UInputAction> ResurrectAction;
	
	void Jump();
	void StopJumping();
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void ToggleMenu();
	void Primary();
	void Secondary();
	void Tertiary();
	void Dash();
	void Emote();
	void Resurrect();
	void ActivateAbility(const FGameplayTag& AbilityTag, const bool bForceEvenIfDead = false) const;
	
	bool IsAlive()const;
	
};
