// Gondos Daniel all rights reserved.


#include "Characters/Components/GD_CharacterWidgetComponent.h"

#include "Blueprint/WidgetTree.h"
#include "Characters/GD_BaseCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "Widgets/Components/GD_StatusWidget.h"

UGD_CharacterWidgetComponent::UGD_CharacterWidgetComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UGD_CharacterWidgetComponent::InitWidget()
{
	if (!GetWidget() && WidgetClass && GetWorld() && !GetWorld()->IsNetMode(NM_DedicatedServer))
	{
		UUserWidget* NewWidget = CreateWidget<UUserWidget>(GetWorld(), WidgetClass);

		if (UGD_StatusWidget* AttributeWidget = Cast<UGD_StatusWidget>(NewWidget))
		{
			// has to be injected before NativeConstruct runs
			AttributeWidget->SetGAS_Owner(Cast<IGD_GASInterface>(GetOwner()));
		}
		else
		{
			//loop over all children on the owned widget, search for Attribute widgets to inject reference before NativeConstruct runs
			NewWidget->WidgetTree->ForEachWidget([this](UWidget* ChildWidget)
			{
				if (UGD_StatusWidget* AttributeWidget = Cast<UGD_StatusWidget>(ChildWidget))
				{
					AttributeWidget->SetGAS_Owner(Cast<IGD_GASInterface>(GetOwner()));
				}
			});
		}

		SetWidget(NewWidget);
	}

	Super::InitWidget();
}

void UGD_CharacterWidgetComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	bool bIsVisible = true;

	if (const APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0))
	{
		const FVector LocalPlayerLoc = PlayerPawn->GetActorLocation();
		const FVector OwnerLoc = GetOwner()->GetActorLocation();
		
		const float VisibilitySqr = VisibilityDistance * VisibilityDistance;
		const float DistSqr = FVector::DistSquared(OwnerLoc, LocalPlayerLoc);

		bIsVisible = (DistSqr <= VisibilitySqr);
	}

	SetVisibility(bIsVisible);
}
