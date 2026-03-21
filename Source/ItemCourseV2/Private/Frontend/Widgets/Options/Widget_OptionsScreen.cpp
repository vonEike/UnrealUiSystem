// Fill out your copyright notice in the Description page of Project Settings.


#include "Frontend/Widgets/Options/Widget_OptionsScreen.h"

#include "ICommonInputModule.h"
#include "Frontend/FrontendDebugHelper.h"
#include "Frontend/Settings/FrontendGameUserSettings.h"
#include "Frontend/Subsystems/FrontendUISubsystem.h"
#include "Frontend/Widgets/Components/FrontendCommonButtonBase.h"
#include "Frontend/Widgets/Components/FrontendCommonListView.h"
#include "Frontend/Widgets/Components/FrontendTabListWidgetBase.h"
#include "Frontend/Widgets/Options/OptionsDataRegistry.h"
#include "Frontend/Widgets/Options/Widget_OptionsDetailsView.h"
#include "Frontend/Widgets/Options/DataObjects/ListDataObject_Collection.h"
#include "Frontend/Widgets/Options/ListEntries/Widget_ListEntry_Base.h"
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
	TabListWidget_OptionTabs->OnTabSelected.AddUniqueDynamic(this, &ThisClass::OnOptionsTabSelected);

	CommonListView_OptionList->OnItemIsHoveredChanged().AddUObject(this, &ThisClass::OnListViewItemHovered);
	CommonListView_OptionList->OnItemSelectionChanged().AddUObject(this, &ThisClass::OnListViewItemSelected);
}

void UWidget_OptionsScreen::NativeOnActivated()
{
	Super::NativeOnActivated();

	for (UListDataObject_Collection* TabCollection : GetOrCreateDataRegistry()->GetRegisteredOptionsTabCollections())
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

void UWidget_OptionsScreen::NativeOnDeactivated()
{
	Super::NativeOnDeactivated();

	UFrontendGameUserSettings::Get()->ApplySettings(true);
}

void UWidget_OptionsScreen::OnOptionsTabSelected(FName TabId)
{
	Widget_OptionsDetailsView->ClearDetailsViewInfo();

	TArray<UListDataObject_Base*> FoundListSourceItems = GetOrCreateDataRegistry()->
		GetListSourceItemBySelectedId(TabId);
	CommonListView_OptionList->SetListItems(FoundListSourceItems);
	CommonListView_OptionList->RequestRefresh();

	if (CommonListView_OptionList->GetNumItems() != 0)
	{
		CommonListView_OptionList->NavigateToIndex(0);
		CommonListView_OptionList->SetSelectedIndex(0);
	}
	ResettableDataArray.Empty();

	for (UListDataObject_Base* FoundListSourceItem : FoundListSourceItems)
	{
		if (!FoundListSourceItem)
		{
			continue;
		}

		if (!FoundListSourceItem->OnListDataModified.IsBoundToObject(this))
		{
			FoundListSourceItem->OnListDataModified.AddUObject(this, &ThisClass::OnListViewListDataModified);
		}
		if (FoundListSourceItem->CanResetBackToDefaultValue())
		{
			ResettableDataArray.AddUnique(FoundListSourceItem);
		}
	}
	if (ResettableDataArray.IsEmpty())
	{
		RemoveActionBinding(ResetActionHandle);
	}
	else
	{
		if (!GetActionBindings().Contains(ResetActionHandle))
		{
			AddActionBinding(ResetActionHandle);
		}
	}
}

void UWidget_OptionsScreen::OnListViewItemHovered(UObject* InHoveredItem, bool bWasHovered)
{
	if (!InHoveredItem)
	{
		return;
	}
	UWidget_ListEntry_Base* HoveredWidget = CommonListView_OptionList->GetEntryWidgetFromItem<
		UWidget_ListEntry_Base>(InHoveredItem);
	check(HoveredWidget);
	HoveredWidget->NativeOnListEntryWidgetHovered(bWasHovered);

	if (bWasHovered)
	{
		Widget_OptionsDetailsView->UpdateDetailsViewInfo(
			CastChecked<UListDataObject_Base>(InHoveredItem),
			TryGetEntryWidgetClassName(HoveredWidget)
		);
	}
	else
	{
		if (UListDataObject_Base* SelectedItem = CommonListView_OptionList->GetSelectedItem<UListDataObject_Base>())
		{
			Widget_OptionsDetailsView->UpdateDetailsViewInfo(
				SelectedItem, TryGetEntryWidgetClassName(SelectedItem)
			);
		}
	}
}

void UWidget_OptionsScreen::OnListViewItemSelected(UObject* InSelectedItem)
{
	if (!InSelectedItem)
	{
		return;
	}
	UListDataObject_Base* CastedUObject = CastChecked<UListDataObject_Base>(InSelectedItem);
	Widget_OptionsDetailsView->UpdateDetailsViewInfo(CastedUObject, TryGetEntryWidgetClassName(InSelectedItem));
}

FString UWidget_OptionsScreen::TryGetEntryWidgetClassName(UObject* InOwningListObject) const
{
	if (UUserWidget* FoundEntryWidget = CommonListView_OptionList->GetEntryWidgetFromItem(InOwningListObject))
	{
		return FoundEntryWidget->GetClass()->GetName();
	}
	return TEXT("Entry Widget Not Valid");
}

void UWidget_OptionsScreen::OnListViewListDataModified(UListDataObject_Base* ModifiedData,
                                                       EOptionListDataModifyReason ModifyReason)
{
	if (!ModifiedData || bIsDataBeingReset)
	{
		return;
	}

	if (ModifiedData->CanResetBackToDefaultValue())
	{
		ResettableDataArray.AddUnique(ModifiedData);

		if (!GetActionBindings().Contains(ResetActionHandle))
		{
			AddActionBinding(ResetActionHandle);
		}
	}
	else
	{
		if (ResettableDataArray.Contains(ModifiedData))
		{
			ResettableDataArray.Remove(ModifiedData);
		}
	}
	if (ResettableDataArray.IsEmpty())
	{
		RemoveActionBinding(ResetActionHandle);
	}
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
	UCommonButtonBase* SelectedTabButton = TabListWidget_OptionTabs->GetTabButtonBaseByID(
		TabListWidget_OptionTabs->GetActiveTab());

	const FString SelectedTabButtonName = CastChecked<UFrontendCommonButtonBase>(SelectedTabButton)->GetButtonText().ToString();

	UFrontendUISubsystem::Get(this)->PushConfirmScreenToModalStackAsync(
		EConfirmScreenType::YesNo,
		FText::FromString(TEXT("RESET SETTINGS")),
		FText::FromString(TEXT("Are you sure you want to reset all settings under the") + SelectedTabButtonName + TEXT(" tab.")),
		[this](EConfirmScreenButtonType ClickedButton)
		{
			if (ClickedButton != EConfirmScreenButtonType::Confirmed)
			{
				return;
			}
			bIsDataBeingReset = true;
			bool bHasResetFailed = false;
			for (UListDataObject_Base* DataToReset : ResettableDataArray)
			{
				if (!DataToReset)
				{
					return;
				}
				if(DataToReset->TryResetBackToDefaultValue())
				{
					Debug::Print(TEXT("Resetting back to default"));
				}
				else
				{
					bHasResetFailed = true;
					Debug::Print(TEXT("Failed to reset"));
				}
			}
			if (!bHasResetFailed)
			{
				ResettableDataArray.Empty();
				RemoveActionBinding(ResetActionHandle);
			}
			bIsDataBeingReset = false;
		}
	);
}

void UWidget_OptionsScreen::OnBackBoundActionTriggered()
{
	DeactivateWidget();
}
