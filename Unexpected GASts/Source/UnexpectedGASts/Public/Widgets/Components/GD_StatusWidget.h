// Gondos Daniel all rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "GD_StatusWidget.generated.h"


class IGD_GASInterface;
class UAttributeSet;
class UAbilitySystemComponent;
//class AGD_BaseCharacter;

UCLASS()
class UNEXPECTEDGASTS_API UGD_StatusWidget : public UCommonUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;

	UFUNCTION()
	virtual void InitializeWidget(UAbilitySystemComponent* ASC, UAttributeSet* AS);

	bool IsASCInitialized() const;

public:
	FORCEINLINE void SetGAS_Owner(const TWeakInterfacePtr<IGD_GASInterface>& InGAS_Owner) { GAS_Owner = InGAS_Owner; }

protected:
	TWeakInterfacePtr<IGD_GASInterface> GAS_Owner; //We can get the attributes from it, what to follow
};
