// Fill out your copyright notice in the Description page of Project Settings.


#include "Frontend/Widgets/Options/DataObjects/ListDataObject_String.h"

void UListDataObject_String::AddDynamicOption(const FString& InStringValue, const FText& InTextValue)
{
	AvailableOptionsStringArray.Add(InStringValue);
	AvailableOptionsTextArray.Add(InTextValue);
}

void UListDataObject_String::AdvanceToNextOption()
{
	if(AvailableOptionsStringArray.IsEmpty())
	{
		return;
	}
	const int32 CurrentDisplayIndex = AvailableOptionsStringArray.IndexOfByKey(CurrentStringValue);
	const int32 IndexToDisplay = CurrentDisplayIndex + 1;

	if (AvailableOptionsStringArray.IsValidIndex(IndexToDisplay))
	{
		CurrentStringValue = AvailableOptionsStringArray[IndexToDisplay];
	}
	else
	{
		CurrentStringValue = AvailableOptionsStringArray[0];
	}
	//delegate here
}

void UListDataObject_String::BackToPreviousOption()
{
	if(AvailableOptionsStringArray.IsEmpty())
	{
		return;
	}
	const int32 CurrentDisplayIndex = AvailableOptionsStringArray.IndexOfByKey(CurrentStringValue);
	const int32 IndexToDisplay = CurrentDisplayIndex - 1;

	if (AvailableOptionsStringArray.IsValidIndex(IndexToDisplay))
	{
		CurrentStringValue = AvailableOptionsStringArray[IndexToDisplay];
	}
	else
	{
		CurrentStringValue = AvailableOptionsStringArray.Last();
	}
	//delegate here
	
}

void UListDataObject_String::OnDataObjectInitialized()
{
	if (!AvailableOptionsStringArray.IsEmpty())
	{
		CurrentStringValue = AvailableOptionsStringArray[0];
	}
	
	if(!TrySetDisplayTextByStringValue(CurrentStringValue))
	{
		CurrentDisplayText = FText::FromString(TEXT("Invalid Option"));
	}
	
}

bool UListDataObject_String::TrySetDisplayTextByStringValue(const FString& InStringValue)
{
	const int32 FoundIndex = AvailableOptionsStringArray.IndexOfByKey(InStringValue);
	
	if(AvailableOptionsTextArray.IsValidIndex(FoundIndex))
	{
		CurrentDisplayText = AvailableOptionsTextArray[FoundIndex];
		return true;
	}
	return false;
}
