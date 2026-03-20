// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Frontend/FrontendTypes/FrontendEnumTypes.h"
#include "Frontend/FrontendTypes/FrontendStructTypes.h"
#include "UObject/Object.h"
#include "ListDataObject_Base.generated.h"

#define LIST_DATA_ACCESSOR(DataType, PropertyName) \
	FORCEINLINE DataType Get##PropertyName() const {return PropertyName;} \
	void Set##PropertyName(DataType In##PropertyName) {PropertyName = In##PropertyName;}

UCLASS(Abstract)
class ITEMCOURSEV2_API UListDataObject_Base : public UObject
{
	GENERATED_BODY()
	
public:
	DECLARE_MULTICAST_DELEGATE_TwoParams(FOnListDataModifiedDelegate, UListDataObject_Base*, EOptionListDataModifyReason)
	
	FOnListDataModifiedDelegate OnListDataModified;
	FOnListDataModifiedDelegate OnDependencyDataModified;
	
	void InitDataObject();
	
	LIST_DATA_ACCESSOR(FName, DataId)
	LIST_DATA_ACCESSOR(FText, DataDisplayName)
	LIST_DATA_ACCESSOR(FText, DescriptionRichText)
	LIST_DATA_ACCESSOR(FText, DisabledRichText)
	LIST_DATA_ACCESSOR(TSoftObjectPtr<UTexture2D>, SoftDescriptionImage)
	LIST_DATA_ACCESSOR(UListDataObject_Base*, ParentData)
	
	virtual TArray<UListDataObject_Base*> GetAllChildListData() const {return  TArray<UListDataObject_Base*>();}
	virtual bool HasAnyChildListData() const {return false;}
	
	virtual bool HasDefaultValue() const {return false;}
	virtual bool CanResetBackToDefaultValue() const {return false;}
	virtual bool TryResetBackToDefaultValue() {return false;}
	
	//Gets called from OptionDataRegistry for adding in edit conditions for the constructed list data object
	void AddEditCondition(const FOptionsDataEditConditionDescriptor& InEditConditionDesc);
	
	//Gets called from OptionDataRegistry to add in dependency data
	void AddEditDependencyData(UListDataObject_Base* InEditDependencyData);
	
	bool IsDataCurrentlyEditable();
	
	void SetShouldApplySettingsImmediately(bool bShouldApplyRightAway) {bShouldApplyChangeImmediately = bShouldApplyRightAway;};
protected:
	//Empty in base class. The Child classes should override it to handle initialization
	virtual void OnDataObjectInitialized();
	
	virtual void NotifyListDataModified(UListDataObject_Base* ModifiedData , EOptionListDataModifyReason ModifiedReason = EOptionListDataModifyReason::DirectlyModified);
	
	// The child class should override this to allow the value to be set to the forced string value
	virtual bool CanSetToForcedStringValue(const FString& InForcedValue) const {return false;}
	
	// The child class should override this to specify how to set the current value to the forced value
	virtual void OnSetForcedStringValue(const FString& InForcedValue) {}
	
	virtual void OnEditDependencyDataModified(UListDataObject_Base* ModifiedDependencyData, EOptionListDataModifyReason ModifyReason);
private:
	FName DataId;
	FText DataDisplayName;
	FText DescriptionRichText;
	FText DisabledRichText;
	TSoftObjectPtr<UTexture2D> SoftDescriptionImage;
	
	UPROPERTY(Transient)
	UListDataObject_Base* ParentData;
	
	bool bShouldApplyChangeImmediately = false;
	
	UPROPERTY(Transient)
	TArray<FOptionsDataEditConditionDescriptor> EditConditionDescArray;
};
