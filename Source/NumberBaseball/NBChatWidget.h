#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Types/SlateEnums.h"
#include "NBChatWidget.generated.h"

class UEditableText;
class UTextBlock;
class SWidget;

UCLASS()
class UNBChatWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;

	virtual TSharedRef<SWidget> RebuildWidget() override;

	UFUNCTION(BlueprintCallable, Category = "Baseball")
	void AddMessage(const FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Baseball")
	void SetNoticeMessage(const FString& Message);

private:
	void BuildChatWidget();

	UFUNCTION()
	void HandleGuessCommitted(const FText& Text, ETextCommit::Type CommitMethod);

	UPROPERTY()
	UTextBlock* NoticeTextBlock = nullptr;

	UPROPERTY()
	UTextBlock* MessageLogTextBlock = nullptr;

	UPROPERTY()
	UEditableText* GuessInputTextBox = nullptr;

	UPROPERTY()
	TArray<FString> MessageHistory;
};