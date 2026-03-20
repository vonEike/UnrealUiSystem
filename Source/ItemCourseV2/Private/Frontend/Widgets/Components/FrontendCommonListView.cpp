// Fill out your copyright notice in the Description page of Project Settings.


#include "Frontend/Widgets/Components/FrontendCommonListView.h"

#include "Editor/WidgetCompilerLog.h"
#include "Frontend/Widgets/Options/DataAsset_DataListEntryMapping.h"
#include "Frontend/Widgets/Options/DataObjects/ListDataObject_Base.h"
#include "Frontend/Widgets/Options/DataObjects/ListDataObject_Collection.h"
#include "Frontend/Widgets/Options/ListEntries/Widget_ListEntry_Base.h"


UUserWidget& UFrontendCommonListView::OnGenerateEntryWidgetInternal(UObject* Item,
                                                                    TSubclassOf<UUserWidget> DesiredEntryClass,
                                                                    const TSharedRef<STableViewBase>& OwnerTable)
{
	if (IsDesignTime())
	{
		return Super::OnGenerateEntryWidgetInternal(Item, DesiredEntryClass, OwnerTable);
	}
	
	if (TSubclassOf<UWidget_ListEntry_Base> FoundWidgetClass = DataAsset_ListEntryMapping->FindEntryWidgetByDataObject(CastChecked<UListDataObject_Base>(Item)))
	{
		return GenerateTypedEntry<UWidget_ListEntry_Base>(FoundWidgetClass, OwnerTable);	}
	else
	{
		return Super::OnGenerateEntryWidgetInternal(Item, DesiredEntryClass, OwnerTable);
	}
}

bool UFrontendCommonListView::OnIsSelectableOrNavigableInternal(UObject* FirstSelectedItem)
{
	return !FirstSelectedItem->IsA<UListDataObject_Collection>();
}
#if WITH_EDITOR
void UFrontendCommonListView::ValidateCompiledDefaults(class IWidgetCompilerLog& CompileLog) const
{
	Super::ValidateCompiledDefaults(CompileLog);
	if (!DataAsset_ListEntryMapping)
	{
		CompileLog.Error(FText::FromString(TEXT("DataAsset List Entry Mapping is not assigned") +
			GetClass()->GetName() + TEXT("This class need a assigned List Entry Mapping")));
	}
}
#endif
