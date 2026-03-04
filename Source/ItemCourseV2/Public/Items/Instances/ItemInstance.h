// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Items/Structures/ItemDisplayInfo.h"
#include "Items/Structures/ItemGameplayInfo.h"
#include "Items/Structures/ItemInstanceSaveGame.h"

#include "UObject/Object.h"
#include "ItemInstance.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnItemStackSizeChangedDelegate, UItemInstance*, item, int32 , OldStackSize, int32, StackSize);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnItemStackSizeDepleted,UItemInstance*, item);


class UItemDefinition;

UCLASS(Blueprintable, BlueprintType)
class ITEMCOURSEV2_API UItemInstance : public UObject
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	TObjectPtr<UItemDefinition> ItemDefinition;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item|Gameplay")
	int32 StackSize;
	
	//events
	UPROPERTY(BlueprintAssignable, Category = "Item|Events")
	FOnItemStackSizeChangedDelegate OnItemStackSizeChanged;
	
	UPROPERTY(BlueprintAssignable, Category = "Item|Events")
	FOnItemStackSizeDepleted OnItemStackSizeDepleted;
	
public:
	UFUNCTION(BlueprintCallable)
	virtual bool InitializeItem(UItemDefinition* InItemDefinition, int32 InStackSize = 1);
	
	UFUNCTION(BlueprintCallable)
	virtual bool InitializeItemFromSave(UItemDefinition* InItemDefinition, FItemInstanceSaveGame InItemSaveData);
	
	UFUNCTION(BlueprintCallable, Category = "Item|Save")
	virtual FItemInstanceSaveGame GetSaveData();
	
	//stack count helpers
	UFUNCTION(BlueprintCallable, Category = "Item|Gameplay")
	bool AddAmountToStackSize(int32 Amount);
	
	UFUNCTION(BlueprintCallable, Category = "Item|Gameplay")
	bool RemoveAmountToStackSize(int32 Amount);
	
	
	//helpers
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Item|Display")
	FItemDisplayInfo GetItemDisplayInfo() const;
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Item|Gameplay")
	FItemGameplayInfo GetItemStackSize() const;
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Item|Classification")
	FGameplayTag GetItemTag() const;
	
	
};