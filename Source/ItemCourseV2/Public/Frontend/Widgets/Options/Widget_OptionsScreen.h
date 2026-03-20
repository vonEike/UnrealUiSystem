// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Frontend/FrontendTypes/FrontendEnumTypes.h"
#include "Frontend/Widgets/Widget_ActivatableBase.h"
#include "Widget_OptionsScreen.generated.h"

class UListDataObject_Base;
class UWidget_OptionsDetailsView;
class UFrontendCommonListView;
class UFrontendTabListWidgetBase;
class UOptionsDataRegistry;
/**
 * 
 */
UCLASS()
class ITEMCOURSEV2_API UWidget_OptionsScreen : public UWidget_ActivatableBase
{
	GENERATED_BODY()

protected:
	//~Begin UUser Widget Interface
	virtual void NativeOnInitialized() override;
	//~End UUser Widget Interface
	
	//~Begin CommonActivatableWidget Interface
	virtual void NativeOnActivated() override;
	virtual void NativeOnDeactivated() override;
	//~End CommonActivatableWidget Interface
	
private:
	UFUNCTION()
	void OnOptionsTabSelected(FName TabId);
	
	void OnListViewItemHovered(UObject* InHoveredItem, bool bWasHovered);
	void OnListViewItemSelected(UObject* InSelectedItem);
	
	FString TryGetEntryWidgetClassName(UObject* InOwningListObject) const;
	
	void OnListViewListDataModified( UListDataObject_Base* ModifiedData, EOptionListDataModifyReason ModifyReason);
	
	//*** Data Registry ****//
	UOptionsDataRegistry* GetOrCreateDataRegistry();

	//Handle the creation of data in the option screen. No direct access.
	UPROPERTY(Transient)
	UOptionsDataRegistry* CreatedOwningDataRegistry;
	//*** Data Registry ****//

	//**** Bound Widget ****//
	UPROPERTY(meta = (BindWidget))
	UFrontendTabListWidgetBase* TabListWidget_OptionTabs;
	
	UPROPERTY(meta = (BindWidget))
	UWidget_OptionsDetailsView* Widget_OptionsDetailsView;
	
	UPROPERTY(meta = (BindWidget))
	UFrontendCommonListView* CommonListView_OptionList;
	//**** Bound Widget ****//

	// **** Bound Action *****//
	UPROPERTY(EditDefaultsOnly, Category = "Frontend Option Screen",
		meta = (RowType = "/Script/CommonUI.CommonInputActionDataBase"))
	FDataTableRowHandle ResetAction;

	FUIActionBindingHandle ResetActionHandle;

	void OnResetBoundActionTriggered();
	void OnBackBoundActionTriggered();
	// **** Bound Action *****//
	
	UPROPERTY(Transient)
	TArray<UListDataObject_Base*> ResettableDataArray;
	
	bool bIsDataBeingReset = false;
	
};
