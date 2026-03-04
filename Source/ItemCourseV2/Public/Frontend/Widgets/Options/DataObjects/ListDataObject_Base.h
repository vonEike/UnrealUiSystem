// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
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
	//declare delegate here
	
	void InitDataObject();
	
	LIST_DATA_ACCESSOR(FName, DataId)
	LIST_DATA_ACCESSOR(FText, DataDisplayName)
	LIST_DATA_ACCESSOR(FText, DescriptionRichText)
	LIST_DATA_ACCESSOR(FText, DisabledRichText)
	LIST_DATA_ACCESSOR(TSoftObjectPtr<UTexture2D>, SoftDescriptionImage)
	LIST_DATA_ACCESSOR(UListDataObject_Base*, ParentData)
	
	virtual TArray<UListDataObject_Base*> GetAllChildListData() const {return  TArray<UListDataObject_Base*>();}
	virtual bool HasAnyChildListData() const {return false;}
	
protected:
	virtual void OnDataObjectInitialized();
	
private:
	FName DataId;
	FText DataDisplayName;
	FText DescriptionRichText;
	FText DisabledRichText;
	TSoftObjectPtr<UTexture2D> SoftDescriptionImage;
	
	UPROPERTY(Transient)
	UListDataObject_Base* ParentData;
	
};
