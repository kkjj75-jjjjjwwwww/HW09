#include "NBBaseballGameMode.h"

#include "Engine/World.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/PlayerState.h"
#include "NBBaseballPlayerController.h"
#include "NBBaseballPlayerState.h"

namespace
{
	FString GetBaseballPlayerLabel(const AGameStateBase* CurrentGameState, const APlayerState* TargetPlayerState)
	{
		if (!IsValid(CurrentGameState) || !IsValid(TargetPlayerState))
		{
			return TEXT("Player");
		}

		for (int32 Index = 0; Index < CurrentGameState->PlayerArray.Num(); ++Index)
		{
			if (CurrentGameState->PlayerArray[Index] == TargetPlayerState)
			{
				return FString::Printf(TEXT("Player%d"), Index + 1);
			}
		}

		return TEXT("Player");
	}
}

ANBBaseballGameMode::ANBBaseballGameMode()
{
	PlayerControllerClass = ANBBaseballPlayerController::StaticClass();
	PlayerStateClass = ANBBaseballPlayerState::StaticClass();
}

void ANBBaseballGameMode::BeginPlay()
{
	Super::BeginPlay();

	ResetGame();
}

FString ANBBaseballGameMode::GenerateRandomAnswer()
{
	TArray<int32> Numbers;
	for (int32 Number = 1; Number <= 9; ++Number)
	{
		Numbers.Add(Number);
	}

	FString NewAnswer;
	for (int32 Index = 0; Index < 3; ++Index)
	{
		const int32 RandomIndex = FMath::RandRange(0, Numbers.Num() - 1);
		NewAnswer += FString::FromInt(Numbers[RandomIndex]);
		Numbers.RemoveAt(RandomIndex);
	}

	return NewAnswer;
}

bool ANBBaseballGameMode::IsValidGuess(const FString& Guess, FString& ErrorMessage) const
{
	if (Guess.Len() != 3)
	{
		ErrorMessage = TEXT("3자리 숫자를 입력해주세요.");
		return false;
	}

	TSet<TCHAR> UsedDigits;
	for (const TCHAR Character : Guess)
	{
		if (!FChar::IsDigit(Character))
		{
			ErrorMessage = TEXT("숫자만 입력해주세요.");
			return false;
		}

		if (Character == TEXT('0'))
		{
			ErrorMessage = TEXT("1~9 사이의 숫자만 입력해주세요.");
			return false;
		}

		if (UsedDigits.Contains(Character))
		{
			ErrorMessage = TEXT("중복되지 않은 숫자를 입력해주세요.");
			return false;
		}

		UsedDigits.Add(Character);
	}

	ErrorMessage.Empty();
	return true;
}

FString ANBBaseballGameMode::CheckAnswer(const FString& Guess) const
{
	int32 StrikeCount = 0;
	int32 BallCount = 0;

	for (int32 GuessIndex = 0; GuessIndex < Guess.Len(); ++GuessIndex)
	{
		const TCHAR GuessDigit = Guess[GuessIndex];

		if (Answer.IsValidIndex(GuessIndex) && Answer[GuessIndex] == GuessDigit)
		{
			++StrikeCount;
			continue;
		}

		if (Answer.Contains(FString::Chr(GuessDigit)))
		{
			++BallCount;
		}
	}

	if (StrikeCount == 0 && BallCount == 0)
	{
		return TEXT("OUT");
	}

	return FString::Printf(TEXT("%dS%dB"), StrikeCount, BallCount);
}

void ANBBaseballGameMode::ProcessGuess(ANBBaseballPlayerController* PlayerController, const FString& Guess)
{
	if (!HasAuthority() || !IsValid(PlayerController))
	{
		return;
	}

	ANBBaseballPlayerState* BaseballPlayerState = Cast<ANBBaseballPlayerState>(PlayerController->PlayerState);
	if (!IsValid(BaseballPlayerState))
	{
		PlayerController->ClientReceiveMessage(TEXT("PlayerState를 찾을 수 없습니다."));
		return;
	}

	const FString PlayerName = GetBaseballPlayerLabel(GameState, BaseballPlayerState);

	if (!BaseballPlayerState->CanTry())
	{
		PlayerController->ClientReceiveMessage(FString::Printf(TEXT("%s 더 이상 시도할 수 없습니다."), *PlayerName));
		return;
	}

	FString ErrorMessage;
	if (!IsValidGuess(Guess, ErrorMessage))
	{
		PlayerController->ClientReceiveMessage(ErrorMessage);
		return;
	}

	BaseballPlayerState->AddTry();

	const FString Result = CheckAnswer(Guess);
	const FString TryText = BaseballPlayerState->GetTryText();
	const FString ResultMessage = FString::Printf(TEXT("%s %s %s -> %s"), *PlayerName, *TryText, *Guess, *Result);

	SendMessageToAllPlayers(ResultMessage);

	if (Result == TEXT("3S0B"))
	{
		SendMessageToAllPlayers(FString::Printf(TEXT("%s 승리!"), *PlayerName));
		ResetGame();
		return;
	}

	if (CheckDraw())
	{
		SendMessageToAllPlayers(TEXT("무승부입니다. 게임을 리셋합니다."));
		ResetGame();
	}
}

bool ANBBaseballGameMode::CheckDraw() const
{
	const AGameStateBase* CurrentGameState = GameState;
	if (!IsValid(CurrentGameState) || CurrentGameState->PlayerArray.Num() == 0)
	{
		return false;
	}

	for (APlayerState* PlayerState : CurrentGameState->PlayerArray)
	{
		const ANBBaseballPlayerState* BaseballPlayerState = Cast<ANBBaseballPlayerState>(PlayerState);
		if (IsValid(BaseballPlayerState) && BaseballPlayerState->CanTry())
		{
			return false;
		}
	}

	return true;
}

void ANBBaseballGameMode::ResetGame()
{
	if (!HasAuthority())
	{
		return;
	}

	Answer = GenerateRandomAnswer();
	UE_LOG(LogTemp, Warning, TEXT("Baseball Answer: %s"), *Answer);

	if (IsValid(GameState))
	{
		for (APlayerState* PlayerState : GameState->PlayerArray)
		{
			if (ANBBaseballPlayerState* BaseballPlayerState = Cast<ANBBaseballPlayerState>(PlayerState))
			{
				BaseballPlayerState->ResetTry();
			}
		}
	}
}

void ANBBaseballGameMode::SendMessageToAllPlayers(const FString& Message) const
{
	const UWorld* World = GetWorld();
	if (!IsValid(World))
	{
		return;
	}

	for (FConstPlayerControllerIterator Iterator = World->GetPlayerControllerIterator(); Iterator; ++Iterator)
	{
		ANBBaseballPlayerController* BaseballPlayerController = Cast<ANBBaseballPlayerController>(Iterator->Get());
		if (IsValid(BaseballPlayerController))
		{
			BaseballPlayerController->ClientReceiveMessage(Message);
		}
	}
}
