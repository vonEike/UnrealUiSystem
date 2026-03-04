// Fill out your copyright notice in the Description page of Project Settings.

#include "Items/Factory/ItemFactory.h"
#include "Items/ItemSystemLogging.h"
#include "Items/ItemSystemSettings.h"
#include "Items/ItemSystemTags.h"
#include "Items/SpawnedItemActor.h"
#include "Items/Assets/ConsumableItemDefinition.h"
#include "Items/Assets/EquippableItemDefinition.h"
#include "Items/Assets/ItemDefinition.h"
#include "Items/Instances/ConsumableItemInstance.h"
#include "Items/Instances/EquippableItemInstance.h"
#include "Items/Instances/ItemInstance.h"

UItemInstance* UItemFactory::CreateItemFromDefinition(UObject* WorldContextObject, UItemDefinition* ItemDefinition, int32 StackSize)
{
	// CHECK NEDDED

	if (!WorldContextObject)
	{
		UE_LOGFMT(ItemLogging, Error, "world Context object is invalid");
		return nullptr;
	}
	if (!ItemDefinition)
	{
		UE_LOGFMT(ItemLogging, Error, "Item Definition is invalid");
		return nullptr;
	}
	
	UItemInstance* NewItem = nullptr;

	if (ItemDefinition->ItemTypeTag.MatchesTagExact(TAG_Item_Type_Equippable))
	{
		if (UEquippableItemDefinition* EquippableItemDefinition = Cast<UEquippableItemDefinition>(ItemDefinition))
		{
			NewItem = CreateEquippableItem(WorldContextObject, EquippableItemDefinition, StackSize );
		}
	}
	
	else if (ItemDefinition->ItemTypeTag.MatchesTag(TAG_Item_Type_Consumable))
	{
		if (UConsumableItemDefinition* ConsumableItemDefinition = Cast<UConsumableItemDefinition>(ItemDefinition))
		{
			NewItem = CreateConsumableItem(WorldContextObject, ConsumableItemDefinition, StackSize);
		}
		
	}
	else
	{
		NewItem = NewObject<UItemInstance>(WorldContextObject);
		NewItem->InitializeItem(ItemDefinition, StackSize);
	}

	if (!NewItem)
	{
		UE_LOGFMT(ItemLogging, Error, "NewItem is invalid");
		return nullptr;
	}
	
	return NewItem;
}

ASpawnedItemActor* UItemFactory::SpawnItemInWorld(UObject* WorldContextObject, UItemInstance* InItemInstance, FVector SpawnLocation, FRotator SpawnRotation)
{
	if (!WorldContextObject)
	{
		UE_LOGFMT(ItemLogging, Error, "World Context object is invalid. Cannot spawn the item");
		return nullptr;
	}
	if (!InItemInstance)
	{
		UE_LOGFMT(ItemLogging, Error, "Item Definition is invalid. Cannot spawn the item");
		return nullptr;
	}
	
	UWorld* World = WorldContextObject->GetWorld();
	
	if (!World)
	{
		UE_LOGFMT(ItemLogging, Error, "Couldn't create the world from world context object. Cannot spawn the item");
		return nullptr;
	}
	const UItemSystemSettings* settings = GetDefault<UItemSystemSettings>();
	
	
	TSubclassOf<ASpawnedItemActor> ActorClass = 
		(InItemInstance->ItemDefinition && InItemInstance->ItemDefinition->DisplayInfo.OverrideWorldDropClass) 
			? InItemInstance->ItemDefinition->DisplayInfo.OverrideWorldDropClass : settings->DefaultSpawnItemClass;

	if (!ActorClass)
	{
		UE_LOGFMT(ItemLogging, Error, "OverrideWorldDropClass is invalid. Cannot spawn the item");
		return nullptr;
	}
	
	FActorSpawnParameters ActorSpawnParameters;
	
	ASpawnedItemActor* SpawnedItemActor = World->SpawnActor<ASpawnedItemActor>(ActorClass, SpawnLocation, SpawnRotation, ActorSpawnParameters);
	
	SpawnedItemActor->InitializeSpawn(InItemInstance);
	
	return SpawnedItemActor;
	
}

UEquippableItemInstance* UItemFactory::CreateEquippableItem(UObject* WorldContextObject,
                                                            UEquippableItemDefinition* EquippableItemDefinition, int32 StackSize)
{
	if (!WorldContextObject)
	{
		UE_LOGFMT(ItemLogging, Error, "World Context object is invalid");
		return nullptr;
	}
	if (!EquippableItemDefinition)
	{
		UE_LOGFMT(ItemLogging, Error, "Item Definition is invalid");
		return nullptr;
	}
	UEquippableItemInstance* NewItem = nullptr;
	
	NewItem = NewObject<UEquippableItemInstance>(WorldContextObject);
	
	NewItem->InitializeItem(EquippableItemDefinition, StackSize);
	
	if (!NewItem)
	{
		UE_LOGFMT(ItemLogging, Error, "NewItem is invalid");
		return nullptr;
	}
	for (auto AttributePair : EquippableItemDefinition->BaseAttributes)
	{
		float FinalAttributeValue = 0.0f;
		if (AttributePair.Value.UseValueRange)
		{
			FinalAttributeValue = FMath::RandRange(AttributePair.Value.MinValue, AttributePair.Value.MaxValue);
			FinalAttributeValue = FMath::RoundToInt(FinalAttributeValue);
		}
		else
		{
			FinalAttributeValue = AttributePair.Value.MaxValue;
		}
		NewItem->Attributes.Add(AttributePair.Key, FinalAttributeValue);
		
	}
	return NewItem;
}

UConsumableItemInstance* UItemFactory::CreateConsumableItem(UObject* WorldContextObject,
	UConsumableItemDefinition* ConsumableItemDefinition, int32 StackSize)
{
	if (!WorldContextObject)
	{
		UE_LOGFMT(ItemLogging, Error, "World Context object is invalid");
		return nullptr;
	}
	if (!ConsumableItemDefinition)
	{
		UE_LOGFMT(ItemLogging, Error, "Consumable ItemDefinition is invalid");
		return nullptr;
	}
	
	UConsumableItemInstance* NewItem = nullptr;
	NewItem = NewObject<UConsumableItemInstance>(WorldContextObject);
	NewItem->InitializeItem(ConsumableItemDefinition, StackSize);
	
	return  NewItem;
}
