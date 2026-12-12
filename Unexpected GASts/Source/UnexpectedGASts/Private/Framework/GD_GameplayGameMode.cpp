// Gondos Daniel all rights reserved.


#include "Framework/GD_GameplayGameMode.h"

#include "EngineUtils.h"
#include "Actors/GD_GoalActorBase.h"
#include "GameFramework/PlayerStart.h"

UClass* AGD_GameplayGameMode::GetDefaultPawnClassForController_Implementation(AController* InController)
{
	//TODO: character and skin selection result comes here
	return Super::GetDefaultPawnClassForController_Implementation(InController);
}

AActor* AGD_GameplayGameMode::ChoosePlayerStart_Implementation(AController* Player)
{
	TArray<APlayerStart*> FreeStarts;
	const FCollisionShape Capsule = FCollisionShape::MakeCapsule(42.f, 96.f);

	for (TActorIterator<AGD_GoalActorBase> It(GetWorld()); It; ++It)
	{
		for (APlayerStart* SpawnPoint : It->SpawnPoints)
		{
			if (!GetWorld()->OverlapAnyTestByChannel(SpawnPoint->GetActorLocation(), FQuat::Identity, ECC_Pawn, Capsule))
			{
				FreeStarts.Add(SpawnPoint);
			}
		}
	}

	if (FreeStarts.Num() > 0)
	{
		return FreeStarts[FMath::RandRange(0, FreeStarts.Num() - 1)];
	}
	return Super::ChoosePlayerStart_Implementation(Player);
}

void AGD_GameplayGameMode::RequestRespawn(AController* Controller)
{
	if (!Controller) return;
	
	Controller->GetPawn()->SetActorTransform( ChoosePlayerStart(Controller)->GetActorTransform());
}
