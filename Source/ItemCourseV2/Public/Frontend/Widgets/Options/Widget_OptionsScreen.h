// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Frontend/Widgets/Widget_ActivatableBase.h"
#include "Widget_OptionsScreen.generated.h"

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
	//~End CommonActivatableWidget Interface
	
private:
	
	UFUNCTION()
	void OnOptionsTabSelected(FName TabId);
	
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
};
