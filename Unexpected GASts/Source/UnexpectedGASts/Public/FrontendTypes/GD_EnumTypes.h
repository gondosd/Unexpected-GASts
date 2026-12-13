#pragma once

UENUM(BlueprintType)
enum class EConfirmScreenType: uint8
{
	Ok,
	YesNo,
	OKCancel,
	YesNoCancel,
	Unknown UMETA(Hidden)
};

UENUM(BlueprintType)
enum class EConfirmScreenButtonType: uint8
{
	Confirmed,
	Declined,
	Cancelled,
	Unknown UMETA(Hidden)
};

UENUM(BlueprintType)
enum class EOptionsListDataModifiedReason: uint8
{
	DirectlyModified,
	DependencyModified,
	ResetToDefault
};


UENUM(BlueprintType)
enum class ERumbleType: uint8
{
	Menu,
	Gameplay,
	Max UMETA(Hidden),
	Unknown UMETA(Hidden)
};

UENUM(BlueprintType)
enum class ETeamType: uint8
{
	RedTeam,
	BlueTeam,
	Max UMETA(Hidden),
	Unknown UMETA(Hidden)
};