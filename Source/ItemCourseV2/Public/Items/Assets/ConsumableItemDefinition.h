// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ItemDefinition.h"
#include "ConsumableItemDefinition.generated.h"

class UConsumableItemEffects;
/**
 * 
 */
UCLASS()
class ITEMCOURSEV2_API UConsumableItemDefinition : public UItemDefinition
{
	GENERATED_BODY()
	
public:
	
	UConsumableItemDefinition();
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced)
	TArray<TObjectPtr<UConsumableItemEffects>> OnConsumeEffects;
};
