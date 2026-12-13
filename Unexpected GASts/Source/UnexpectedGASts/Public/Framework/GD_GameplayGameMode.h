// Gondos Daniel all rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "FrontendTypes/GD_EnumTypes.h"
#include "GameFramework/GameModeBase.h"
#include "GD_GameplayGameMode.generated.h"

UCLASS()
class UNEXPECTEDGASTS_API AGD_GameplayGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	virtual UClass* GetDefaultPawnClassForController_Implementation(AController* InController) override;
	virtual AActor* ChoosePlayerStart_Implementation(AController* Player) override;
	virtual void Logout(AController* ExitingPlayer) override;

	UFUNCTION(BlueprintCallable)
	void RequestRespawn(AController* Controller);
	
protected:
	virtual bool ShouldSpawnAtStartSpot(AController* Player) override { return false; }
		
	ETeamType GetNextBalancedTeam() const;
	
private:
	UPROPERTY(EditDefaultsOnly, Category="Spawning")
	float RespawnDelay = 3.f;
	
	//UPROPERTY()
	TMultiMap<ETeamType, AController*> TeamComp;
	

};
