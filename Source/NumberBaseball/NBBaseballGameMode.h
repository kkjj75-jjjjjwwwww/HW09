#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "NBBaseballGameMode.generated.h"

class ANBBaseballPlayerController;

UCLASS()
class ANBBaseballGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ANBBaseballGameMode();

	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category = "Baseball")
	FString GenerateRandomAnswer();

	UFUNCTION(BlueprintCallable, Category = "Baseball")
	bool IsValidGuess(const FString& Guess, FString& ErrorMessage) const;

	UFUNCTION(BlueprintCallable, Category = "Baseball")
	FString CheckAnswer(const FString& Guess) const;

	UFUNCTION(BlueprintCallable, Category = "Baseball")
	void ProcessGuess(ANBBaseballPlayerController* PlayerController, const FString& Guess);

	UFUNCTION(BlueprintCallable, Category = "Baseball")
	bool CheckDraw() const;

	UFUNCTION(BlueprintCallable, Category = "Baseball")
	void ResetGame();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Baseball")
	FString Answer;

private:
	void SendMessageToAllPlayers(const FString& Message) const;
};
