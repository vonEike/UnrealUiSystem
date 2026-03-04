// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/Factory/CreateItemFromSaveAsync.h"

#include "Engine/AssetManager.h"
#include "Items/ItemSystemLogging.h"
#include "Items/Assets/ItemDefinition.h"
#include "Items/Factory/ItemFactory.h"
#include "Items/Instances/ItemInstance.h"

UCreateItemFromSaveAsync* UCreateItemFromSaveAsync::CreateItemFromSaveAsync(UObject* WorldContextObject,
                                                                            const FItemInstanceSaveGame& SaveGame)
{
	UCreateItemFromSaveAsync* Node = NewObject<UCreateItemFromSaveAsync>();
	Node->WorldContextObject = WorldContextObject;
	Node->SaveGame = SaveGame;
	return Node;
	
}

void UCreateItemFromSaveAsync::Activate()
{
	UAssetManager::Get().LoadPrimaryAsset(SaveGame.PrimaryAssetId, TArray<FName>(),
		FStreamableDelegate::CreateUObject(this, &UCreateItemFromSaveAsync::HandleAssetOnLoad));
}

void UCreateItemFromSaveAsync::HandleAssetOnLoad()
{
	UObject* LoadedAsset = UAssetManager::Get().GetPrimaryAssetObject(SaveGame.PrimaryAssetId);
	
	if (!LoadedAsset)
	{
		UE_LOGFMT(ItemLogging, Error, "Unable to load an asset. Loaded asset is invalid");
		OnItemCreatedFailure.Broadcast();
		return;
	}
	UItemDefinition* ItemDefinition = Cast<UItemDefinition>(LoadedAsset);
	
	if (!ItemDefinition)
	{
		UE_LOGFMT(ItemLogging, Error, "Unable to load an asset. Casted item definition is invalid");
		OnItemCreatedFailure.Broadcast();
		return;
	}
	
	UItemInstance* Item = UItemFactory::CreateItemFromDefinition(WorldContextObject, ItemDefinition, SaveGame.StackSize);
	
	if (!Item)
	{
		UE_LOGFMT(ItemLogging, Error, "Unable to load an asset. Item itself is invalid");
		OnItemCreatedFailure.Broadcast();
		return;
	}
	UE_LOGFMT(ItemLogging, Log, "Item successfully created");
	OnItemCreatedSuccess.Broadcast(ItemDefinition);
}
