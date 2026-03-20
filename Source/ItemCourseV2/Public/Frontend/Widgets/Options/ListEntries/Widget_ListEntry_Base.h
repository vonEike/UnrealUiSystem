// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "Blueprint/IUserObjectListEntry.h"
#include "Frontend/FrontendTypes/FrontendEnumTypes.h"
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
	
public:
	UFUNCTION(BlueprintImplementableEvent, meta=(DisplayName = "On List Entry Widget Hovered"))
	void BP_OnListEntryWidgetHovered(bool bWasHovered, bool bIsEntryWidgetStillSelected);
	
	void NativeOnListEntryWidgetHovered(bool bWasHovered);
protected:
	//~Begin IUserObjectListEntry Interface
	virtual void NativeOnListItemObjectSet(UObject* ListItemObject) override;	
	//~End IUserObjectListEntry Interface
	
	//The Child class should override this function to handle the initialization needed.
	virtual void OnOwningListDataObjectSet(UListDataObject_Base* InOwningListDataObject);
	
	//The Child class should override this function to update UI values after the data object has been modified. Super call is not needed.
	virtual void OnOwningListDataObjectModified(UListDataObject_Base* OwningModifiedData, EOptionListDataModifyReason ModifyReason);
	
	virtual void OnOwningDependencyDataObjectModified(UListDataObject_Base* OwningModifiedDependencyData, EOptionListDataModifyReason ModifyReason);
	
	//The child class should override this to change an editable state of the widget it owns. Super call is expected.
	virtual void OnToggleEditableState(bool bIsEditable);
	
	void SelectThisEntryWidget();
private:
	//**** Bound Widget ****//
	UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional, AllowPrivateAccess = "true"))
	UCommonTextBlock* CommonText_SettingDisplayName;
	//**** Bound Widget ****//
	
	UPROPERTY(Transient)
	UListDataObject_Base* CachedOwningDataObject;
	
};
