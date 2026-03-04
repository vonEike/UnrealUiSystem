// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "ConsumableItemInterface.generated.h"

// This class does not need to be modified.
UINTERFACE()
class UConsumableItemInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class ITEMCOURSEV2_API IConsumableItemInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	bool ConsumeItem(AActor* TargetActor);
	
};
