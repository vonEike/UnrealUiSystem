#pragma once

#include "ItemGameplayInfo.generated.h"

USTRUCT(BlueprintType)
struct FItemGameplayInfo
{
	GENERATED_BODY()
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Gameplay Info", meta=(ClampMin = -1))
	int MaxStackSize = 1;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Gameplay Info", meta=(ClampMin = 0))
	float Weight = 1.0f;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Gameplay Info", meta=(ClampMin = 0))
	float BaseValue = 0.0f;
};
