#include "NBBaseballPlayerState.h"

#include "Net/UnrealNetwork.h"

ANBBaseballPlayerState::ANBBaseballPlayerState()
{
	CurrentTry = 0;
	MaxTry = 3;
}

void ANBBaseballPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ANBBaseballPlayerState, CurrentTry);
	DOREPLIFETIME(ANBBaseballPlayerState, MaxTry);
}

void ANBBaseballPlayerState::AddTry()
{
	if (CanTry())
	{
		++CurrentTry;
	}
}

void ANBBaseballPlayerState::ResetTry()
{
	CurrentTry = 0;
}

bool ANBBaseballPlayerState::CanTry() const
{
	return CurrentTry < MaxTry;
}

FString ANBBaseballPlayerState::GetTryText() const
{
	return FString::Printf(TEXT("[%d / %d]"), CurrentTry, MaxTry);
}
