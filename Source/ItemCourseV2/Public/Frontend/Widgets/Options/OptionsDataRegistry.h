// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "OptionsDataRegistry.generated.h"

class UListDataObject_Base;
class UListDataObject_Collection;
/**
 * 
 */
UCLASS()
class ITEMCOURSEV2_API UOptionsDataRegistry : public UObject
{
	GENERATED_BODY()
	
public:
	//Gets called by the option screen right after an object of type Registry is created
	void InitOptionsDataRegistry(ULocalPlayer* InOwningLocalPlayer);
	
	const TArray<UListDataObject_Collection*>& GetRegisteredOptionsTabCollections() const { return RegisteredOptionsTabCollections; }
	
	TArray<UListDataObject_Base*> GetListSourceItemBySelectedId(FName& InTabId);
	
	void FindChildListDataRecursively(UListDataObject_Base* InParentListData, TArray<UListDataObject_Base*>& OutAllChildListData);
	
private:
	void InitGameplayCollectionTab();
	void InitAudioCollectionTab();
	void InitVideoCollectionTab();
	void InitControlCollectionTab();
	
	UPROPERTY(Transient)
	TArray<UListDataObject_Collection*> RegisteredOptionsTabCollections;
	
};
