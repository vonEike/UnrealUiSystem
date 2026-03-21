// Fill out your copyright notice in the Description page of Project Settings.


#include "Frontend/Widgets/Options/DataObjects/ListDataObject_String.h"

#include "Frontend/Widgets/Options/OptionsDataInteractionHelper.h"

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
	
	TrySetDisplayTextByStringValue(CurrentStringValue);
	if (DataDynamicGetter)
	{
		DataDynamicSetter->SetValueFromString(CurrentStringValue);
		NotifyListDataModified(this);
	}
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
	TrySetDisplayTextByStringValue(CurrentStringValue);
	if (DataDynamicGetter)
	{
		DataDynamicSetter->SetValueFromString(CurrentStringValue);
		NotifyListDataModified(this);
	}
	
}

void UListDataObject_String::OnDataObjectInitialized()
{
	if (!AvailableOptionsStringArray.IsEmpty())
	{
		CurrentStringValue = AvailableOptionsStringArray[0];
	}
	if (DataDynamicGetter)
	{
		if(!DataDynamicGetter->GetValueAsString().IsEmpty())
		{
			CurrentStringValue = DataDynamicGetter->GetValueAsString();
		}
	}
	if(!TrySetDisplayTextByStringValue(CurrentStringValue))
	{
		CurrentDisplayText = FText::FromString(TEXT("Invalid Option"));
	}
	
}

bool UListDataObject_String::CanResetBackToDefaultValue() const
{
	return HasDefaultValue() && CurrentStringValue != GetDefaultValueAsString();
}

bool UListDataObject_String::TryResetBackToDefaultValue()
{
	if (CanResetBackToDefaultValue())
	{
		CurrentStringValue = GetDefaultValueAsString();
		
		TrySetDisplayTextByStringValue(CurrentStringValue);
		if (DataDynamicSetter)
		{
			DataDynamicSetter->SetValueFromString(CurrentStringValue);
			
			NotifyListDataModified(this,EOptionListDataModifyReason::ResetToDefault);
			
			return true;
		}
	}
	return false;
}

bool UListDataObject_String::CanSetToForcedStringValue(const FString& InForcedValue) const
{
	return CurrentStringValue != InForcedValue;
}

void UListDataObject_String::OnSetForcedStringValue(const FString& InForcedValue)
{
	CurrentStringValue = InForcedValue;
	
	TrySetDisplayTextByStringValue(CurrentStringValue);
	if (DataDynamicSetter)
	{
		DataDynamicSetter->SetValueFromString(CurrentStringValue);
		
		NotifyListDataModified(this,EOptionListDataModifyReason::DependencyModified);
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


//************ UListDataObject_StringInteger ************//
void UListDataObject_StringInteger::AddIntegerOption(int32 InIntValue, const FText& InDisplayText)
{
	AddDynamicOption(LexToString(InIntValue), InDisplayText);
}

void UListDataObject_StringInteger::OnDataObjectInitialized()
{
	Super::OnDataObjectInitialized();

	if (!TrySetDisplayTextByStringValue(CurrentStringValue))
	{
		CurrentDisplayText = FText::FromString(TEXT("Custom"));
	}
}

void UListDataObject_StringInteger::OnEditDependencyDataModified(UListDataObject_Base* ModifiedDependencyData,
	EOptionListDataModifyReason ModifyReason)
{
	if (DataDynamicGetter)
	{
		if (CurrentStringValue == DataDynamicGetter->GetValueAsString())
		{
			return;
		}
		CurrentStringValue = DataDynamicGetter->GetValueAsString();
		
		if(!TrySetDisplayTextByStringValue(CurrentStringValue))
		{
			CurrentDisplayText = FText::FromString(TEXT("Custom"));
		}
		
		NotifyListDataModified(this,EOptionListDataModifyReason::DependencyModified);
	}
	
	Super::OnEditDependencyDataModified(ModifiedDependencyData, ModifyReason);
}

//************ UListDataObject_StringInteger ************//
