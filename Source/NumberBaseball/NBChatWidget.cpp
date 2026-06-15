#include "NBChatWidget.h"

#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/EditableText.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Styling/SlateTypes.h"
#include "NBBaseballPlayerController.h"
#include "Widgets/SWidget.h"

void UNBChatWidget::NativeConstruct()
{
	Super::NativeConstruct();

	UE_LOG(LogTemp, Warning, TEXT("NBChatWidget NativeConstruct Called"));
}

TSharedRef<SWidget> UNBChatWidget::RebuildWidget()
{
	UE_LOG(LogTemp, Warning, TEXT("NBChatWidget RebuildWidget Called"));

	BuildChatWidget();

	return Super::RebuildWidget();
}

void UNBChatWidget::AddMessage(const FString& Message)
{
	if (MessageLogTextBlock)
	{
		MessageLogTextBlock->SetText(FText::FromString(Message));
	}
}

void UNBChatWidget::SetNoticeMessage(const FString& Message)
{
	if (NoticeTextBlock)
	{
		NoticeTextBlock->SetText(FText::FromString(Message));
	}
}

void UNBChatWidget::BuildChatWidget()
{
	UE_LOG(LogTemp, Warning, TEXT("NBChatWidget BuildChatWidget Called"));

	if (!WidgetTree)
	{
		UE_LOG(LogTemp, Warning, TEXT("WidgetTree Invalid"));
		return;
	}

	UE_LOG(LogTemp, Warning, TEXT("WidgetTree Valid"));

	UCanvasPanel* RootCanvas = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("RootCanvas"));
	WidgetTree->RootWidget = RootCanvas;
	UE_LOG(LogTemp, Warning, TEXT("RootWidget Set: %s"), WidgetTree->RootWidget ? TEXT("true") : TEXT("false"));

	NoticeTextBlock = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("NoticeTextBlock"));
	NoticeTextBlock->SetText(FText::GetEmpty());
	NoticeTextBlock->SetJustification(ETextJustify::Center);
	NoticeTextBlock->SetColorAndOpacity(FSlateColor(FLinearColor::Yellow));
	NoticeTextBlock->SetShadowOffset(FVector2D(2.0f, 2.0f));
	NoticeTextBlock->SetAutoWrapText(true);

	if (UCanvasPanelSlot* NoticeSlot = RootCanvas->AddChildToCanvas(NoticeTextBlock))
	{
		NoticeSlot->SetAnchors(FAnchors(0.5f, 0.0f));
		NoticeSlot->SetAlignment(FVector2D(0.5f, 0.0f));
		NoticeSlot->SetPosition(FVector2D(0.0f, 40.0f));
		NoticeSlot->SetSize(FVector2D(900.0f, 80.0f));
	}

	UBorder* ChatBorder = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("ChatBorder"));
	ChatBorder->SetBrushColor(FLinearColor(0.02f, 0.02f, 0.02f, 0.85f));
	ChatBorder->SetPadding(FMargin(12.0f));

	if (UCanvasPanelSlot* ChatSlot = RootCanvas->AddChildToCanvas(ChatBorder))
	{
		ChatSlot->SetAnchors(FAnchors(0.0f, 1.0f, 1.0f, 1.0f));
		ChatSlot->SetAlignment(FVector2D(0.0f, 1.0f));
		ChatSlot->SetOffsets(FMargin(20.0f, -20.0f, 20.0f, 220.0f));
	}

	UVerticalBox* ChatVerticalBox = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("ChatVerticalBox"));
	ChatBorder->SetContent(ChatVerticalBox);

	UTextBlock* GuideTextBlock = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("GuideTextBlock"));
	GuideTextBlock->SetText(FText::FromString(TEXT("숫자 3자리를 입력하고 Enter를 누르세요.")));
	GuideTextBlock->SetColorAndOpacity(FSlateColor(FLinearColor::White));

	if (UVerticalBoxSlot* GuideSlot = ChatVerticalBox->AddChildToVerticalBox(GuideTextBlock))
	{
		GuideSlot->SetSize(FSlateChildSize(ESlateSizeRule::Automatic));
		GuideSlot->SetPadding(FMargin(0.0f, 0.0f, 0.0f, 6.0f));
	}

	MessageLogTextBlock = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("MessageLogTextBlock"));
	MessageLogTextBlock->SetText(FText::GetEmpty());
	MessageLogTextBlock->SetColorAndOpacity(FSlateColor(FLinearColor::White));
	MessageLogTextBlock->SetAutoWrapText(true);

	if (UVerticalBoxSlot* LogSlot = ChatVerticalBox->AddChildToVerticalBox(MessageLogTextBlock))
	{
		LogSlot->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
		LogSlot->SetPadding(FMargin(0.0f, 0.0f, 0.0f, 8.0f));
	}

	UBorder* InputBorder = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("InputBorder"));
	InputBorder->SetBrushColor(FLinearColor::White);
	InputBorder->SetPadding(FMargin(8.0f, 4.0f));

	GuessInputTextBox = WidgetTree->ConstructWidget<UEditableText>(UEditableText::StaticClass(), TEXT("GuessInputTextBox"));
	GuessInputTextBox->SetHintText(FText::FromString(TEXT("예: 123")));
	GuessInputTextBox->WidgetStyle.ColorAndOpacity = FSlateColor(FLinearColor::Black);
	GuessInputTextBox->OnTextCommitted.AddDynamic(this, &UNBChatWidget::HandleGuessCommitted);

	InputBorder->SetContent(GuessInputTextBox);

	if (UVerticalBoxSlot* InputSlot = ChatVerticalBox->AddChildToVerticalBox(InputBorder))
	{
		InputSlot->SetSize(FSlateChildSize(ESlateSizeRule::Automatic));
	}
}

void UNBChatWidget::HandleGuessCommitted(const FText& Text, ETextCommit::Type CommitMethod)
{
	if (CommitMethod != ETextCommit::OnEnter)
	{
		return;
	}

	const FString Guess = Text.ToString().TrimStartAndEnd();
	if (Guess.IsEmpty())
	{
		return;
	}

	SetNoticeMessage(TEXT(""));

	ANBBaseballPlayerController* BaseballPlayerController = Cast<ANBBaseballPlayerController>(GetOwningPlayer());
	if (IsValid(BaseballPlayerController))
	{
		BaseballPlayerController->ServerSubmitGuess(Guess);
	}

	if (GuessInputTextBox)
	{
		GuessInputTextBox->SetText(FText::GetEmpty());
		GuessInputTextBox->SetKeyboardFocus();
	}
}
