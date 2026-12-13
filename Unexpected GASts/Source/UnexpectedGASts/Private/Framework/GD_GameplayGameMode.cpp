// Gondos Daniel all rights reserved.


#include "Framework/GD_GameplayGameMode.h"

#include "EngineUtils.h"
#include "Actors/GD_GoalActorBase.h"
#include "Components/CapsuleComponent.h"
#include "Engine/OverlapResult.h"
#include "GameFramework/Character.h"
#include "GameFramework/PlayerStart.h"

ETeamType AGD_GameplayGameMode::GetNextBalancedTeam() const
{
	const int32 RedCount = TeamComp.Num(ETeamType::RedTeam);
	const int32 BlueCount = TeamComp.Num(ETeamType::BlueTeam);

	if (RedCount != BlueCount)
		return (RedCount < BlueCount) ? ETeamType::RedTeam : ETeamType::BlueTeam;

	return FMath::RandBool() ? ETeamType::RedTeam : ETeamType::BlueTeam;
}

UClass* AGD_GameplayGameMode::GetDefaultPawnClassForController_Implementation(AController* InController)
{
	//TODO: character and skin selection result comes here
	return Super::GetDefaultPawnClassForController_Implementation(InController);
}

AActor* AGD_GameplayGameMode::ChoosePlayerStart_Implementation(AController* Player)
{
	TArray<APlayerStart*> FreeStarts;
	FCollisionShape Capsule = FCollisionShape::MakeCapsule(42.f, 96.f);

	if (ACharacter* Character = Cast<ACharacter>(Player->GetPawn()))
		if (UCapsuleComponent* CapsuleComponent = Character->GetCapsuleComponent())
			Capsule = CapsuleComponent->GetCollisionShape();


	if (TeamComp.FindKey(Player) == nullptr) //Add to a team if its not assigned already
		TeamComp.Add(GetNextBalancedTeam(), Player);

	const ETeamType* AssignedTeam = TeamComp.FindKey(Player);

	//Cycle through all Bases for spawners
	for (TActorIterator<AGD_GoalActorBase> It(GetWorld()); It; ++It)
	{
		if (!AssignedTeam || It->TeamType != *AssignedTeam)
			continue;

		for (APlayerStart* SpawnPoint : It->SpawnPoints)
		{
			TArray<FOverlapResult> Overlaps;
			GetWorld()->OverlapMultiByChannel(Overlaps, SpawnPoint->GetActorLocation(), FQuat::Identity, ECC_Pawn, Capsule);

			for (const FOverlapResult& Result : Overlaps)
			{
				if (Cast<APawn>(Result.GetActor()))
					continue;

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

void AGD_GameplayGameMode::Logout(AController* ExitingPlayer)
{
	if (ExitingPlayer)
	{
		if (const ETeamType* Team = TeamComp.FindKey(ExitingPlayer))
		{
			TeamComp.RemoveSingle(*Team, ExitingPlayer);
		}
		else
		{
			// Fallback
			TeamComp.RemoveSingle(ETeamType::RedTeam, ExitingPlayer);
			TeamComp.RemoveSingle(ETeamType::BlueTeam, ExitingPlayer);
		}
	}
	Super::Logout(ExitingPlayer);
}

void AGD_GameplayGameMode::RequestRespawn(AController* Controller)
{
	if (!Controller) return;

	Controller->GetPawn()->SetActorTransform(ChoosePlayerStart(Controller)->GetActorTransform());
}
