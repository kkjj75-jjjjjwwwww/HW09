#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "NBBaseballPlayerController.generated.h"

class UNBChatWidget;

UCLASS()
class ANBBaseballPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	virtual void BeginPlay() override;

	UFUNCTION(Exec)
	void SubmitGuess(const FString& Guess);

	UFUNCTION(Server, Reliable, BlueprintCallable, Category = "Baseball")
	void ServerSubmitGuess(const FString& Guess);

	UFUNCTION(Client, Reliable, Category = "Baseball")
	void ClientReceiveMessage(const FString& Message);

protected:
	UPROPERTY()
	UNBChatWidget* ChatWidget = nullptr;
};
