// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ItemInstance.h"
#include "Items/Interfaces/ConsumableItemInterface.h"
#include "ConsumableItemInstance.generated.h"

/**
 * 
 */
UCLASS()
class ITEMCOURSEV2_API UConsumableItemInstance : public UItemInstance, public IConsumableItemInterface
{
	GENERATED_BODY()
	
public:
	UFUNCTION()
	bool ConsumeItem_Implementation(AActor* TargetActor);
	
};
