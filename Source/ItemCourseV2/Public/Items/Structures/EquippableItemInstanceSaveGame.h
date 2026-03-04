#pragma once
#include "GameplayTagContainer.h"

#include "EquippableItemInstanceSaveGame.generated.h"

USTRUCT(BlueprintType, Blueprintable)
struct FEquippableItemInstanceSaveGame
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TMap<FGameplayTag, float> Attributes;
	
	
};
