#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "NBBaseballPlayerState.generated.h"

UCLASS()
class ANBBaseballPlayerState : public APlayerState
{
	GENERATED_BODY()

public:
	ANBBaseballPlayerState();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintCallable, Category = "Baseball")
	void AddTry();

	UFUNCTION(BlueprintCallable, Category = "Baseball")
	void ResetTry();

	UFUNCTION(BlueprintCallable, Category = "Baseball")
	bool CanTry() const;

	UFUNCTION(BlueprintCallable, Category = "Baseball")
	FString GetTryText() const;

protected:
	UPROPERTY(Replicated, VisibleAnywhere, BlueprintReadOnly, Category = "Baseball")
	int32 CurrentTry;

	UPROPERTY(Replicated, EditDefaultsOnly, BlueprintReadOnly, Category = "Baseball")
	int32 MaxTry;
};
