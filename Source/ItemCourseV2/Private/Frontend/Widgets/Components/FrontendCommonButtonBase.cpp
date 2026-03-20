// Fill out your copyright notice in the Description page of Project Settings.


#include "Frontend/Widgets/Components/FrontendCommonButtonBase.h"

#include "Frontend/FrontendSystemLogging.h"
#include "CommonTextBlock.h"
#include "Frontend/Subsystems/FrontendUISubsystem.h"

void UFrontendCommonButtonBase::SetButtonText(FText InText)
{
	if (!CommonTextBlock_ButtonText)
	{
		
		UE_LOGFMT(FrontendLogging, Warning , "CommonTextBlock_ButtonText is invalid. Cannot set text for the button");
		if (!InText.IsEmpty())
		{
			UE_LOGFMT(FrontendLogging, Warning , "InText {0}", *InText.ToString());
		}
		return;
	}
	if (InText.IsEmpty())
	{
		UE_LOGFMT(FrontendLogging, Warning , "InText is empty. Cannot set text for the button");
		return;
	}
	CommonTextBlock_ButtonText->SetText(bUserUpperCaseForButtonText ? InText.ToUpper() : InText);
}

FText UFrontendCommonButtonBase::GetButtonText() const
{
	if (CommonTextBlock_ButtonText)
	{
		return CommonTextBlock_ButtonText->GetText();
	}
	return FText();
}

void UFrontendCommonButtonBase::NativePreConstruct()
{
	Super::NativePreConstruct();
	SetButtonText(ButtonDisplayText);
}

void UFrontendCommonButtonBase::NativeOnCurrentTextStyleChanged()
{
	Super::NativeOnCurrentTextStyleChanged();
	if (CommonTextBlock_ButtonText)
	{
		CommonTextBlock_ButtonText->SetStyle(GetCurrentTextStyleClass());
	}
}

void UFrontendCommonButtonBase::NativeOnHovered()
{
	Super::NativeOnHovered();
	if (!ButtonDisplayText.IsEmpty())
	{
		UFrontendUISubsystem::Get(this)->OnButtonDescriptionTextUpdated.Broadcast(this, ButtonDescriptionText);
	}
}

void UFrontendCommonButtonBase::NativeOnUnhovered()
{
	Super::NativeOnUnhovered();
	
	UFrontendUISubsystem::Get(this)->OnButtonDescriptionTextUpdated.Broadcast(this, FText::GetEmpty());
}
