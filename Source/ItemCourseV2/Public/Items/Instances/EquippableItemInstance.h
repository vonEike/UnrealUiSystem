// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "ItemInstance.h"
#include "EquippableItemInstance.generated.h"


UCLASS()
class ITEMCOURSEV2_API UEquippableItemInstance : public UItemInstance
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TMap<FGameplayTag, float> Attributes;
	
public:
	
	virtual FItemInstanceSaveGame GetSaveData() override;
	
	virtual bool InitializeItemFromSave(UItemDefinition* InItemDefinition, FItemInstanceSaveGame InItemSaveData) override;
	
	UFUNCTION(BlueprintCallable)
	float GetAttributeValueByTag(FGameplayTag AttributeTag);
	
};
