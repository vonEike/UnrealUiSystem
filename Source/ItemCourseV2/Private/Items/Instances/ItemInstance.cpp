// Fill out your copyright notice in the Description page of Project Settings.

#include "Items/Instances/ItemInstance.h"

#include "Items/ItemSystemLogging.h"
#include "Items/Assets/ItemDefinition.h"
#include "Logging/StructuredLog.h"


bool UItemInstance::InitializeItem(UItemDefinition* InItemDefinition, int32 InStackSize)
{
	if (!InItemDefinition)
	{
		UE_LOGFMT(ItemLogging, Error, "Item definition failed");
		return false;
	}
	ItemDefinition = InItemDefinition;
	
	StackSize = FMath::Clamp(InStackSize, 0, InItemDefinition->GameplayInfo.MaxStackSize);
	
	UE_LOGFMT(ItemLogging, Log, "Item initialized");
	
	return true;
}

bool UItemInstance::InitializeItemFromSave(UItemDefinition* InItemDefinition, FItemInstanceSaveGame InItemSaveData)
{
	if (!InItemDefinition)
	{
		UE_LOGFMT(ItemLogging, Error, "Item definition failed");
		return false;
	}
	
	ItemDefinition = InItemDefinition;
	StackSize = InItemSaveData.StackSize;
	
	UE_LOGFMT(ItemLogging, Log, "Item initialized from save");
	
	return true;
}

FItemInstanceSaveGame UItemInstance::GetSaveData()
{
	FItemInstanceSaveGame SaveGame;
	SaveGame.PrimaryAssetId = ItemDefinition->GetPrimaryAssetId();
	SaveGame.StackSize = StackSize;
	return SaveGame;
}

bool UItemInstance::AddAmountToStackSize(int32 Amount)
{
	
	//CHECKS NEEDED
	const int32 OldStackSize = StackSize;
	StackSize += Amount;
	OnItemStackSizeChanged.Broadcast(this, OldStackSize, StackSize);
	return true;
}

bool UItemInstance::RemoveAmountToStackSize(int32 Amount)
{
	
	//CHECKS NEEDED
	const int32 OldStackSize = StackSize;
	StackSize -= Amount;
	OnItemStackSizeChanged.Broadcast(this, OldStackSize, StackSize);
	if (StackSize <= 0)
	{
		OnItemStackSizeDepleted.Broadcast(this);	
	}
	return true;
}

FItemDisplayInfo UItemInstance::GetItemDisplayInfo() const
{
	if (ItemDefinition)
	{
		return ItemDefinition->DisplayInfo;
	}
	return FItemDisplayInfo();
}

FItemGameplayInfo UItemInstance::GetItemStackSize() const
{
	if (ItemDefinition)
	{
		return ItemDefinition->GameplayInfo;
	}
	return FItemGameplayInfo();
}

FGameplayTag UItemInstance::GetItemTag() const
{
	if (ItemDefinition)
	{
		return ItemDefinition->ItemRarityTag;
	}
	return FGameplayTag();
}
