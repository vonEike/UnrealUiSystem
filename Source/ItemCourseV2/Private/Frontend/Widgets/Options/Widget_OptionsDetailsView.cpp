// Fill out your copyright notice in the Description page of Project Settings.


#include "Frontend/Widgets/Options/Widget_OptionsDetailsView.h"
#include "CommonLazyImage.h"
#include "CommonRichTextBlock.h"
#include "CommonTextBlock.h"
#include "Frontend/Widgets/Options/DataObjects/ListDataObject_Base.h"

void UWidget_OptionsDetailsView::UpdateDetailsViewInfo(UListDataObject_Base* InDataObject,
                                                       const FString& InEntryWidgetClassName)
{
	if (!InDataObject)
	{
		return;
	}
	CommonTextBlock_Title->SetText(InDataObject->GetDataDisplayName());
	
	if (!InDataObject->GetSoftDescriptionImage().IsNull())
	{
		CommonLazyImage_DescriptionImage->SetBrushFromLazyTexture(InDataObject->GetSoftDescriptionImage());
		CommonLazyImage_DescriptionImage->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
	}
	else
	{
		CommonLazyImage_DescriptionImage->SetVisibility(ESlateVisibility::Collapsed);
	}
	CommonRichText_Description->SetText(InDataObject->GetDescriptionRichText());
	FString DynamicRichText = FString::Printf(
		TEXT("Data object class: <Bold>%s</>\n \nWidget Entry Class <Bold>%s</>"),
		*InDataObject->GetClass()->GetName(), *InEntryWidgetClassName
		);
	
	CommonRichText_DynamicDetails->SetText(FText::FromString(DynamicRichText));
	CommonRichText_DisabledReason->SetText(InDataObject->IsDataCurrentlyEditable() ? FText::GetEmpty() : InDataObject->GetDisabledRichText());
}

void UWidget_OptionsDetailsView::ClearDetailsViewInfo()
{
	CommonTextBlock_Title->SetText(FText::GetEmpty());
	CommonLazyImage_DescriptionImage->SetVisibility(ESlateVisibility::Collapsed);
	CommonRichText_Description->SetText(FText::GetEmpty());
	CommonRichText_DynamicDetails->SetText(FText::GetEmpty());
	CommonRichText_DisabledReason->SetText(FText::GetEmpty());
}

void UWidget_OptionsDetailsView::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	ClearDetailsViewInfo();
}
