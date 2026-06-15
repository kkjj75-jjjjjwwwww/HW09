#include "NBBaseballPlayerController.h"

#include "Engine/Engine.h"
#include "NBChatWidget.h"
#include "NBBaseballGameMode.h"

void ANBBaseballPlayerController::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(LogTemp, Warning, TEXT("NB PlayerController BeginPlay"));
	UE_LOG(LogTemp, Warning, TEXT("IsLocalController: %s"), IsLocalController() ? TEXT("true") : TEXT("false"));

	if (IsLocalController())
	{
		ChatWidget = CreateWidget<UNBChatWidget>(this, UNBChatWidget::StaticClass());
		if (ChatWidget)
		{
			UE_LOG(LogTemp, Warning, TEXT("ChatWidget Create Success"));
			ChatWidget->AddToViewport(100);
			UE_LOG(LogTemp, Warning, TEXT("ChatWidget AddToViewport Called"));
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("ChatWidget Create Failed"));
		}

		FInputModeGameAndUI InputMode;
		InputMode.SetHideCursorDuringCapture(false);
		SetInputMode(InputMode);
		bShowMouseCursor = true;
	}
}

void ANBBaseballPlayerController::SubmitGuess(const FString& Guess)
{
	ServerSubmitGuess(Guess.TrimStartAndEnd());
}

void ANBBaseballPlayerController::ServerSubmitGuess_Implementation(const FString& Guess)
{
	ANBBaseballGameMode* BaseballGameMode = GetWorld() ? GetWorld()->GetAuthGameMode<ANBBaseballGameMode>() : nullptr;
	if (IsValid(BaseballGameMode))
	{
		BaseballGameMode->ProcessGuess(this, Guess);
	}
}

void ANBBaseballPlayerController::ClientReceiveMessage_Implementation(const FString& Message)
{
	if (ChatWidget)
	{
		ChatWidget->AddMessage(Message);

		const bool bIsNoticeMessage =
			Message.Contains(TEXT("승리")) ||
			Message.Contains(TEXT("무승부")) ||
			Message.Contains(TEXT("리셋"));

		if (bIsNoticeMessage)
		{
			ChatWidget->SetNoticeMessage(Message);
		}
		else
		{
			ChatWidget->SetNoticeMessage(TEXT(""));
		}
	}
}
