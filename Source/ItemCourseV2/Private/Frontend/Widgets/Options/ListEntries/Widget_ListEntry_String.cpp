// Fill out your copyright notice in the Description page of Project Settings.


#include "Frontend/Widgets/Options/ListEntries/Widget_ListEntry_String.h"

#include "Frontend/Widgets/Components/FrontendCommonButtonBase.h"
#include "Frontend/Widgets/Components/FrontendCommonRotator.h"
#include "Frontend/Widgets/Options/DataObjects/ListDataObject_String.h"

void UWidget_ListEntry_String::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	CommonButton_NextSetting->OnClicked().AddUObject(this, &ThisClass::OnNextSettingButtonPressed);
	CommonButton_PreviousSetting->OnClicked().AddUObject(this, &ThisClass::OnPreviousSettingButtonPressed);
	
	CommonRotator_AvailableSettings->OnClicked().AddLambda([this](){SelectThisEntryWidget();});
}

void UWidget_ListEntry_String::OnOwningListDataObjectSet(UListDataObject_Base* InOwningListDataObject)
{
	Super::OnOwningListDataObjectSet(InOwningListDataObject);
	
	CachedOwningStringDataObject = CastChecked<UListDataObject_String>(InOwningListDataObject);
	
	CommonRotator_AvailableSettings->PopulateTextLabels(CachedOwningStringDataObject->GetAvailableOptionsTextArray());
	
	CommonRotator_AvailableSettings->SetSelectedOptionByText(CachedOwningStringDataObject->GetCurrentDisplayText());
	
}

void UWidget_ListEntry_String::OnOwningListDataObjectModified(UListDataObject_Base* OwningModifiedData,
	EOptionListDataModifyReason ModifyReason)
{
	if (CachedOwningStringDataObject)
	{
		CommonRotator_AvailableSettings->SetSelectedOptionByText(CachedOwningStringDataObject->GetCurrentDisplayText());
	}
}

void UWidget_ListEntry_String::OnToggleEditableState(bool bIsEditable)
{
	Super::OnToggleEditableState(bIsEditable);
	
	CommonRotator_AvailableSettings->SetIsEnabled(bIsEditable);
	CommonButton_NextSetting->SetIsEnabled(bIsEditable);
	CommonButton_PreviousSetting->SetIsEnabled(bIsEditable);
}

void UWidget_ListEntry_String::OnNextSettingButtonPressed()
{
	if (CachedOwningStringDataObject)
	{
		CachedOwningStringDataObject->AdvanceToNextOption();
	}
	SelectThisEntryWidget();
}

void UWidget_ListEntry_String::OnPreviousSettingButtonPressed()
{
	if (CachedOwningStringDataObject)
	{
		CachedOwningStringDataObject->BackToPreviousOption();
	}
	SelectThisEntryWidget();
}
