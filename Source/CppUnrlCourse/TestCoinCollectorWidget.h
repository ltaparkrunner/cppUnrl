// (C)Make your game!

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TestCoinCollectorWidget.generated.h"

/**
 * 
 */
UCLASS()
class CPPUNRLCOURSE_API UTestCoinCollectorWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(BlueprintReadWrite, Category="Coin")
	int32 CoinCount;
};
