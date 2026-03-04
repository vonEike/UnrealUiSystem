// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ItemDefinition.h"
#include "EquippableItemDefinition.generated.h"

USTRUCT(BlueprintType)
struct FEquipmentSlotAttributeRange
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (ClampMin = 0))
	float MaxValue = 5.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (EditCondition = "UseValueRange", EditConditionHides, ClapMin = 0))
	float MinValue = 0.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool UseValueRange = false;
};

UCLASS()
class ITEMCOURSEV2_API UEquippableItemDefinition : public UItemDefinition
{
	GENERATED_BODY()
	
public:
	UEquippableItemDefinition();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item|Slot", meta = (GameplayTagFilter = "Item.EquipmentSlot"))
	FGameplayTag EquipmentSlotTag;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item|Attributes", meta = (GameplayTagFilter = "Item.Attributes"))
	TMap<FGameplayTag, FEquipmentSlotAttributeRange> BaseAttributes;
	
};
