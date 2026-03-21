// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Frontend/Widgets/Options/DataObjects/ListDataObject_Value.h"
#include "ListDataObject_String.generated.h"

/**
 * 
 */
UCLASS()
class ITEMCOURSEV2_API UListDataObject_String : public UListDataObject_Value
{
	GENERATED_BODY()
public:
	void AddDynamicOption(const FString& InStringValue, const FText& InTextValue);
	void AdvanceToNextOption();
	void BackToPreviousOption();

protected:
	//~Begin UListDataObject_Base Interface
	virtual void OnDataObjectInitialized() override;
	virtual bool CanResetBackToDefaultValue() const override;
	virtual bool TryResetBackToDefaultValue() override;
	
	virtual bool CanSetToForcedStringValue(const FString& InForcedValue) const override;
	virtual void OnSetForcedStringValue(const FString& InForcedValue) override;
	//~End UListDataObject_Base Interface
	
	bool TrySetDisplayTextByStringValue(const FString& InStringValue);
	
	FString CurrentStringValue;
	FText CurrentDisplayText;
	
	TArray<FString> AvailableOptionsStringArray;
	TArray<FText> AvailableOptionsTextArray;
	
public:
	FORCEINLINE const TArray<FText>& GetAvailableOptionsTextArray() const { return AvailableOptionsTextArray; }
	FORCEINLINE FText GetCurrentDisplayText() const { return CurrentDisplayText; }
};


//************ UListDataObject_StringEnum ************//
UCLASS()
class ITEMCOURSEV2_API UListDataObject_StringEnum : public UListDataObject_String
{
	GENERATED_BODY()
	
public:

	template<typename EnumType>
	void AddEnumOption(EnumType InEnumOption, const FText& InDisplayText)
	{
		const UEnum* StaticEnumOption = StaticEnum<EnumType>();
		const FString ConvertedEnumString = StaticEnumOption->GetNameStringByValue(InEnumOption);
		
		AddDynamicOption(ConvertedEnumString, InDisplayText);
	}
	
	template<typename EnumType>
	EnumType GetCurrentValueAsEnum() const
	{
		const UEnum* StaticEnumOption = StaticEnum<EnumType>();
		
		return (EnumType)StaticEnumOption->GetValueByNameString(CurrentStringValue);
	}
	template<typename EnumType>
	void SetDefaultValueFromEnumOption(EnumType InEnumOption)
	{
		const UEnum* StaticEnumOption = StaticEnum<EnumType>();
		const FString ConvertedEnumString = StaticEnumOption->GetNameStringByValue(InEnumOption);
		
		SetDefaultValueFromString(ConvertedEnumString);
	}
};
//************ UListDataObject_StringEnum ************//


//************ UListDataObject_StringInteger ************//
UCLASS()
class ITEMCOURSEV2_API UListDataObject_StringInteger : public UListDataObject_String
{
	GENERATED_BODY()
	
public:
	void AddIntegerOption(int32 InIntValue, const FText& InDisplayText);
	
protected:
	
	//~Begin UListDataObject_String Interface
	virtual void OnDataObjectInitialized() override;
	virtual void OnEditDependencyDataModified(UListDataObject_Base* ModifiedDependencyData, EOptionListDataModifyReason ModifyReason) override;
	//~Begin UListDataObject_String Interface
	
};

//************ UListDataObject_StringInteger ************//