// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "ItemFactory.generated.h"

class ASpawnedItemActor;
class UConsumableItemDefinition;
class UConsumableItemInstance;
class UEquippableItemDefinition;
class UEquippableItemInstance;
class UItemDefinition;
class UItemInstance;

UCLASS()
class ITEMCOURSEV2_API UItemFactory : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, Category = "Item Creation", meta = (WorldContext = "WorldContextObject"))
	static UItemInstance* CreateItemFromDefinition(UObject* WorldContextObject, UItemDefinition* ItemDefinition, int32 StackSize = 1);
	
	UFUNCTION(BlueprintCallable, Category = "Item Creation", meta = (WorldContext = "WorldContextObject"))
	static ASpawnedItemActor* SpawnItemInWorld(UObject* WorldContextObject, UItemInstance* InItemInstance, FVector SpawnLocation, FRotator SpawnRotation);
	
private:
	static UEquippableItemInstance* CreateEquippableItem(UObject* WorldContextObject, UEquippableItemDefinition* EquippableItemDefinition, int32 StackSize = 1);
	
	static UConsumableItemInstance* CreateConsumableItem(UObject* WorldContextObject, UConsumableItemDefinition* ConsumableItemDefinition, int32 StackSize = 1);
};