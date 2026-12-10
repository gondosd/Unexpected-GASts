// Gondos Daniel all rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "UObject/Interface.h"
#include "GD_GASInterface.generated.h"

#define UE_API UNEXPECTEDGASTS_API
class UAttributeSet;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FASCInitialized, UAbilitySystemComponent*, ASC, UAttributeSet*, AS);

UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))
class UGD_GASInterface : public UAbilitySystemInterface
{
	GENERATED_BODY()
};

class IGD_GASInterface: public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	virtual FASCInitialized& GetASCInitializedDelegate() = 0;
	
	virtual UAttributeSet* GetAttributeSet() const = 0;
};

#undef UE_API
