// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "Blueprint/IUserObjectListEntry.h"
#include "Widget_ListEntry_Base.generated.h"

class UListDataObject_Base;
class UCommonTextBlock;
/**
 * 
 */
UCLASS(Abstract, BlueprintType, meta = (DisableNativeTick))
class ITEMCOURSEV2_API UWidget_ListEntry_Base : public UCommonUserWidget, public IUserObjectListEntry
{
	GENERATED_BODY()
	
protected:
	//~Begin IUserObjectListEntry Interface
	virtual void NativeOnListItemObjectSet(UObject* ListItemObject) override;	
	//~End IUserObjectListEntry Interface
	
	//The Child class should override this function to handle the initialization needed.
	virtual void OnOwningListDataObjectSet(UListDataObject_Base* InOwningListDataObject);
	
private:
	//**** Bound Widget ****//
	UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional, AllowprivateAccess = "true"))
	UCommonTextBlock* CommonText_SettingDisplayName;
	//**** Bound Widget ****//
	
	UPROPERTY(Transient)
	UListDataObject_Base* CachedOwningDataObject;
	
};
