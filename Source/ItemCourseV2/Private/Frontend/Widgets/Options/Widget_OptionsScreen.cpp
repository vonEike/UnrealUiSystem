// Fill out your copyright notice in the Description page of Project Settings.


#include "Frontend/Widgets/Options/Widget_OptionsScreen.h"

#include "ICommonInputModule.h"
#include "Frontend/FrontendDebugHelper.h"
#include "Frontend/Widgets/Components/FrontendCommonListView.h"
#include "Frontend/Widgets/Components/FrontendTabListWidgetBase.h"
#include "Frontend/Widgets/Options/OptionsDataRegistry.h"
#include "Frontend/Widgets/Options/DataObjects/ListDataObject_Collection.h"
#include "Input/CommonUIInputTypes.h"


void UWidget_OptionsScreen::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (!ResetAction.IsNull())
	{
		ResetActionHandle = RegisterUIActionBinding(
			FBindUIActionArgs(
				ResetAction,
				true,
				FSimpleDelegate::CreateUObject(this, &ThisClass::OnResetBoundActionTriggered)
			)
		);
	}
	RegisterUIActionBinding(
		FBindUIActionArgs(ICommonInputModule::GetSettings().GetDefaultBackAction(),
		                  true,
		                  FSimpleDelegate::CreateUObject(this, &ThisClass::OnBackBoundActionTriggered)
		)
	);
	TabListWidget_OptionTabs->OnTabSelected.AddUniqueDynamic(this,&ThisClass::OnOptionsTabSelected);
}

void UWidget_OptionsScreen::NativeOnActivated()
{
	Super::NativeOnActivated();
	
	for  (UListDataObject_Collection* TabCollection : GetOrCreateDataRegistry()->GetRegisteredOptionsTabCollections())
	{
		if (!TabCollection)
		{
			continue;
		}
		const FName TabId = TabCollection->GetDataId();
		
		if (TabListWidget_OptionTabs->GetTabButtonBaseByID(TabId))
		{
			continue;
		}
		
		TabListWidget_OptionTabs->RequestRegisteredTab(TabId, TabCollection->GetDataDisplayName());
	}
}

void UWidget_OptionsScreen::OnOptionsTabSelected(FName TabId)
{
	TArray<UListDataObject_Base*> FoundListSourceItems = GetOrCreateDataRegistry()->GetListSourceItemBySelectedId(TabId);
	CommonListView_OptionList->SetListItems(FoundListSourceItems);
	CommonListView_OptionList->RequestRefresh();
	
}

UOptionsDataRegistry* UWidget_OptionsScreen::GetOrCreateDataRegistry()
{
	if (!CreatedOwningDataRegistry)
	{
		CreatedOwningDataRegistry = NewObject<UOptionsDataRegistry>();
		CreatedOwningDataRegistry->InitOptionsDataRegistry(GetOwningLocalPlayer());
	}

	checkf(CreatedOwningDataRegistry, TEXT("Data Registry for option screen is invalid"));
	
	return CreatedOwningDataRegistry;
}

void UWidget_OptionsScreen::OnResetBoundActionTriggered()
{
	Debug::Print(TEXT("RESET BOUND ACTION TRIGGERED"));
}

void UWidget_OptionsScreen::OnBackBoundActionTriggered()
{
	DeactivateWidget();
}
