// Fill out your copyright notice in the Description page of Project Settings.


#include "Frontend/Widgets/Options/DataAsset_DataListEntryMapping.h"

#include "Frontend/Widgets/Options/DataObjects/ListDataObject_Base.h"

TSubclassOf<UWidget_ListEntry_Base> UDataAsset_DataListEntryMapping::FindEntryWidgetByDataObject(
	UListDataObject_Base* InDataObject) const
{
	check(InDataObject);
	
	for (UClass* FoundParentClass = InDataObject->GetClass(); FoundParentClass; FoundParentClass = FoundParentClass->GetSuperClass() )
	{
		if (TSubclassOf<UListDataObject_Base> ConvertedParentClass = TSubclassOf<UListDataObject_Base>(FoundParentClass))
		{
			if (ObjectDataListEntryMap.Contains(ConvertedParentClass))
			{
				return ObjectDataListEntryMap.FindRef(ConvertedParentClass);
			}
		}
	}
	return TSubclassOf<UWidget_ListEntry_Base>();
}
