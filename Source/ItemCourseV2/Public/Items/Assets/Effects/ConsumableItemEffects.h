// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "ConsumableItemEffects.generated.h"


class UConsumableItemInstance;

UCLASS(Abstract, Blueprintable, BlueprintType, EditInlineNew)
class ITEMCOURSEV2_API UConsumableItemEffects : public UObject
{
	GENERATED_BODY()
	
public:
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText Name;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<USoundBase> OnConsumeSoundEffect;
	
public:
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	bool ApplyConsumeEffect(AActor* TargetActor, UConsumableItemInstance* ConsumableItemInstance);
};
