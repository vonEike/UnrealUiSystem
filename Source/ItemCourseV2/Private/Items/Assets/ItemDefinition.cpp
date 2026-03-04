// Fill out your copyright notice in the Description page of Project Settings.


#include "Public/Items/Assets/ItemDefinition.h"

#include "Items/ItemSystemTags.h"

UItemDefinition::UItemDefinition()
{
	ItemTypeTag = TAG_Item_Type_Basic;
	ItemRarityTag = TAG_Item_Rarity_Rare;
}

FPrimaryAssetId UItemDefinition::GetPrimaryAssetId() const
{
	return FPrimaryAssetId(ItemTypeTag.GetTagName(), GetFName());
}
