// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/Instances/EquippableItemInstance.h"

#include "Items/ItemSystemLogging.h"
#include "Items/Assets/ItemDefinition.h"
#include "Items/Structures/EquippableItemInstanceSaveGame.h"

FItemInstanceSaveGame UEquippableItemInstance::GetSaveData()
{
	FItemInstanceSaveGame SaveGame;
	SaveGame.StackSize = StackSize;
	SaveGame.PrimaryAssetId = ItemDefinition->GetPrimaryAssetId();
	
	FEquippableItemInstanceSaveGame EquipSaveData;
	EquipSaveData.Attributes.Append(Attributes);
	
	SaveGame.CustomItemData.InitializeAs<FEquippableItemInstanceSaveGame>(EquipSaveData);
	
	return SaveGame;
}

bool UEquippableItemInstance::InitializeItemFromSave(UItemDefinition* InItemDefinition,
	FItemInstanceSaveGame InItemSaveData)
{
	if (!Super::InitializeItemFromSave(InItemDefinition, InItemSaveData))
	{
		UE_LOGFMT(ItemLogging, Error, "Couldn't initialize item from save data");
		return false;
	}
	const FEquippableItemInstanceSaveGame* DataPtr = InItemSaveData.CustomItemData.GetPtr<FEquippableItemInstanceSaveGame>();
	
	if (!DataPtr)
	{
		UE_LOGFMT(ItemLogging, Error, "Couldn't find item from save data");
		return false;
	}
	Attributes.Append(DataPtr->Attributes);
	return true;
}

float UEquippableItemInstance::GetAttributeValueByTag(FGameplayTag AttributeTag)
{
	if (Attributes.Contains(AttributeTag))
	{
		return Attributes[AttributeTag];
	}
	return 0.0f;
}
