// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Items/Structures/ItemInstanceSaveGame.h"
#include "Kismet/BlueprintAsyncActionBase.h"
#include "CreateItemFromSaveAsync.generated.h"


class UItemDefinition;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnItemCreatedSuccess, UItemDefinition*, Item);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnItemCreatedFailure);

UCLASS()
class ITEMCOURSEV2_API UCreateItemFromSaveAsync : public UBlueprintAsyncActionBase
{
	GENERATED_BODY()
	
public:
	UPROPERTY(BlueprintAssignable)
	FOnItemCreatedSuccess OnItemCreatedSuccess;
	
	UPROPERTY(BlueprintAssignable)
	FOnItemCreatedFailure OnItemCreatedFailure;
	
public:
	UFUNCTION(BlueprintCallable, meta=(WorldContext = "WorldContextObject" , BlueprintInternalUseOnly = "true"), Category = "Item Factory", DisplayName = "Load Item From Save")
	static UCreateItemFromSaveAsync* CreateItemFromSaveAsync(UObject* WorldContextObject, const FItemInstanceSaveGame& SaveGame);
	
	virtual void Activate() override;
	
private:
	
	UPROPERTY()
	UObject* WorldContextObject;
	
	FItemInstanceSaveGame SaveGame;
	
private:
	UFUNCTION()
	void HandleAssetOnLoad();	
};
