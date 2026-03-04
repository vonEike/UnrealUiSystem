// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Engine/DataAsset.h"
#include "Public/Items/Structures/ItemDisplayInfo.h"
#include "Public/Items/Structures/ItemGameplayInfo.h"
#include "ItemDefinition.generated.h"


UCLASS(Blueprintable, BlueprintType)
class ITEMCOURSEV2_API UItemDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()
	

public:
	
	UItemDefinition();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Display")
	FItemDisplayInfo DisplayInfo;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Classification", meta = (GameplayTagFilter = "Item.Type"))
	FGameplayTag ItemTypeTag;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Classification", meta = (GameplayTagFilter = "Item.Rarity"))
	FGameplayTag ItemRarityTag;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GameplayInfo")
	FItemGameplayInfo GameplayInfo;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Meta")
	FGameplayTagContainer MetaTags;
	
	virtual FPrimaryAssetId GetPrimaryAssetId() const override;
	
	
};
